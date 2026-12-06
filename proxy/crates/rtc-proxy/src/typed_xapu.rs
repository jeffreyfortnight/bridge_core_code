#![allow(non_snake_case, unsafe_op_in_unsafe_fn)]

use core::ffi::c_void;
use std::collections::{HashMap, VecDeque};
use std::sync::{Mutex, OnceLock};
use crate::typed_common::{
    apu_bridge_enabled, ensure_init, hex, read_bytes_guarded, trace, writable_len, E_INVALIDARG,
    E_NOTIMPL, E_POINTER, S_OK,
};

const E_OUTOFMEMORY: i32 = 0x8007_000E_u32 as i32;

pub const CONNECT_INPUT_BYTES: usize = 24;
pub const CONNECT_OUTPUT_BYTES: usize = 16;
const INPUT_BASE_DATA_LENGTH: usize = 12;
const INPUT_OPTIONS: usize = 20;
const OPTION_RESULT_READY_EVENT: u32 = 8;
const PAGE: usize = 0x1000;
const MEM_RESERVE_COMMIT: u32 = 0x3000;
const MEM_RELEASE: u32 = 0x8000;
const PAGE_READWRITE: u32 = 0x04;

// P-0030: XApu command/result pipeline (mf_x__xapu.h), pack(1) layouts.
const XAPU_E_QUEUE_FULL: i32 = 0x8AC8_1000u32 as i32;
const XAPU_E_PENDING_RESULTS: i32 = 0x8AC8_1001u32 as i32;
const XAPU_E_INVALID_COMMAND: i32 = 0x8AC8_1002u32 as i32;
const XAPU_E_INVALID_STREAM: i32 = 0x8AC8_1003u32 as i32;
const XAPU_E_PROCESSING_ERROR: i32 = 0x8AC8_1007u32 as i32;

const CMD_ID_BYTES: usize = 24;
const ACTIVATE_BYTES: usize = 56; // 24 + 4+4+8+4+4+8
const PROCESS_BYTES: usize = 64;  // 24 + 4+4+4+4+4+8+4+8
pub const RESULT_BYTES: usize = 80;

const ST_OUTPUT_READY: u32 = 1;
const OPT_SIGNAL_ON_COMPLETION: u32 = 1;
const NO_TRUNCATION: u32 = 0xFFFF_FFFF;

// P-0031: ACP->XApu bridge. State lives in audio_x; apu_x finds it by export.
const BRIDGE_TAIL: usize = 64 << 10; // our private reserve past the title's baseData
const BRIDGE_SLICE: usize = 4096;
static OWED: std::sync::atomic::AtomicU32 = std::sync::atomic::AtomicU32::new(0);
static BRIDGE_SEQ: std::sync::atomic::AtomicU32 = std::sync::atomic::AtomicU32::new(0);
static LIVE: Mutex<Vec<usize>> = Mutex::new(Vec::new()); // live connection handles

fn bridge_on() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| std::env::var("RTC_APU_ACP_XAPU_BRIDGE").map(|v| v == "1").unwrap_or(false))
}

fn bridge_frames() -> u32 {
    static F: OnceLock<u32> = OnceLock::new();
    *F.get_or_init(|| std::env::var("RTC_APU_BRIDGE_FRAMES").ok().and_then(|v| v.parse().ok()).unwrap_or(0))
}
fn bridge_channels() -> u32 {
    static F: OnceLock<u32> = OnceLock::new();
    *F.get_or_init(|| std::env::var("RTC_APU_BRIDGE_CHANNELS").ok().and_then(|v| v.parse().ok()).unwrap_or(1))
}

#[link(name = "kernel32")]
unsafe extern "system" {
    fn VirtualAlloc(a: *mut c_void, s: usize, t: u32, p: u32) -> *mut c_void;
    fn VirtualFree(a: *mut c_void, s: usize, t: u32) -> i32;
    fn CreateEventW(a: *const c_void, m: i32, i: i32, n: *const u16) -> *mut c_void;
    fn CloseHandle(h: *mut c_void) -> i32;
    fn SetEvent(h: *mut c_void) -> i32;
    fn GetCurrentThreadId() -> u32;
}

fn xapu_pipeline_enabled() -> bool {
    static ON: OnceLock<bool> = OnceLock::new();
    *ON.get_or_init(|| std::env::var("RTC_APU_XAPU_PIPELINE").map(|v| v == "1").unwrap_or(false))
}

#[derive(Clone, Copy)]
struct Stream {
    channels: u32,
    start_pitch: f32,
    active: bool,
    pending: u32,
}

struct Connection {
    base: usize,
    base_len: usize,
    event: usize,
    options: u32,
    process_type: u32,
    max_streams: u32,
    max_queued: u32,
    max_frame_out: u32,
    streams: HashMap<u32, Stream>,
    results: VecDeque<[u8; RESULT_BYTES]>,
    total_commands: u32,
    total_results: u32,
    tail: usize,      // base + round_page(base_len): our private reserve
    tail_len: usize,  // BRIDGE_TAIL (0 when bridge off)
    tail_cursor: u32, // ring slice cursor
}

fn round_page(n: usize) -> usize {
    n.saturating_add(PAGE - 1) & !(PAGE - 1)
}

// little-endian field helpers (packed structs)
fn rd32(b: &[u8], off: usize) -> u32 {
    u32::from_le_bytes(b[off..off + 4].try_into().unwrap())
}
fn rd64(b: &[u8], off: usize) -> u64 {
    u64::from_le_bytes(b[off..off + 8].try_into().unwrap())
}
fn rd32f(b: &[u8], off: usize) -> f32 {
    f32::from_le_bytes(b[off..off + 4].try_into().unwrap())
}
fn wr32(b: &mut [u8], off: usize, v: u32) {
    b[off..off + 4].copy_from_slice(&v.to_le_bytes());
}
fn wr64(b: &mut [u8], off: usize, v: u64) {
    b[off..off + 8].copy_from_slice(&v.to_le_bytes());
}
fn wr32f(b: &mut [u8], off: usize, v: f32) {
    b[off..off + 4].copy_from_slice(&v.to_le_bytes());
}

fn zero_result() -> [u8; RESULT_BYTES] {
    [0u8; RESULT_BYTES]
}
fn echo_only_result(id: &[u8]) -> [u8; RESULT_BYTES] {
    let mut r = zero_result();
    r[..CMD_ID_BYTES].copy_from_slice(&id[..CMD_ID_BYTES]); // id incl. context — unchanged
    r
}
fn in_base(c: &Connection, p: u64, len: u64) -> bool {
    p != 0 && p >= c.base as u64 && p.saturating_add(len) <= (c.base + c.base_len) as u64
}

// P-0031 B2: synth a contract-valid dry result in our private tail (never in title data).
unsafe fn synth_result(c: &mut Connection) -> [u8; RESULT_BYTES] {
    let n = (c.tail_cursor as usize) % (BRIDGE_TAIL / BRIDGE_SLICE);
    c.tail_cursor = c.tail_cursor.wrapping_add(1);
    let out_ptr = (c.tail + n * BRIDGE_SLICE) as u64;
    let in_ptr = out_ptr + 2048; // inside the same slice
    let seq = BRIDGE_SEQ.fetch_add(1, std::sync::atomic::Ordering::SeqCst) + 1;

    let mut r = zero_result();
    wr32(&mut r, 0, 3);  // id.type = Process
    wr32(&mut r, 4, 0);  // id.streamIndex
    wr32(&mut r, 8, seq);// id.sequence — monotonic
    wr32(&mut r, 12, 0); // id.options
    wr64(&mut r, 16, 0); // id.context = 0 (optional per header)
    wr32(&mut r, 24, ST_OUTPUT_READY);
    wr64(&mut r, 28, 0); // stateData
    wr64(&mut r, 36, 1); // totalExecutionTime µs > 0
    wr32(&mut r, 44, S_OK as u32);
    let ch = bridge_channels().max(1) as u64;
    let want_frames = bridge_frames() as u64;
    let out_len = if want_frames > 0 {
        ((want_frames * ch * 4).min(BRIDGE_SLICE as u64)) as usize
    } else {
        0
    };
    // DoD #C guard: the only write we ever do lands inside [tail, tail+tail_len).
    let in_our_tail = n * BRIDGE_SLICE + out_len <= c.tail_len;
    if out_len > 0 && in_our_tail {
        core::ptr::write_bytes(out_ptr as *mut u8, 0, out_len); // silence in our tail
    }
    let out_len = if out_len > 0 && in_our_tail { out_len as u32 } else { 0 };
    wr32(&mut r, 48, (out_len as u64 / (ch * 4)) as u32); // outputFrameCount
    wr32(&mut r, 52, out_len); // outputDataLength
    wr64(&mut r, 56, out_ptr); // NON-ZERO, valid, in our tail
    wr32f(&mut r, 64, 1.0);    // currentPitch
    wr32(&mut r, 68, 16);      // inputDataLength, multiple of 16
    wr64(&mut r, 72, in_ptr);  // NON-ZERO
    r
}

/// Called from apu_x (AcpHal::SubmitCommand). Returns the new owed size.
#[cfg(windows)]
#[no_mangle]
pub unsafe extern "system" fn rtc_xapu_bridge_owe(n: u32) -> u32 {
    if !bridge_on() {
        return 0;
    }
    // Push straight into live connections if any (avoids the owe/flush race).
    // The guard is held across the pushes: disconnect frees under the same lock, so no use-after-free.
    let live = LIVE.lock().unwrap_or_else(|e| e.into_inner());
    if !live.is_empty() {
        for &h in live.iter() {
            let c = &mut *(h as *mut Connection);
            for _ in 0..n {
                let r = synth_result(c);
                c.results.push_back(r);
            }
            if c.event != 0 {
                SetEvent(c.event as *mut c_void);
            }
        }
        trace(&format!("BRIDGE push tid={} +{n} -> live={} (owed closed)", GetCurrentThreadId(), live.len()));
        return 0;
    }
    drop(live);
    let v = OWED.fetch_add(n, std::sync::atomic::Ordering::SeqCst) + n;
    trace(&format!("BRIDGE owe tid={} +{n} -> owed={v}", GetCurrentThreadId()));
    v
}

/// Diagnostic: number of live connections the bridge sees.
#[cfg(windows)]
#[no_mangle]
pub unsafe extern "system" fn rtc_xapu_bridge_live() -> u32 {
    LIVE.lock().unwrap_or_else(|e| e.into_inner()).len() as u32
}

#[cfg(windows)]
#[no_mangle]
pub unsafe extern "system" fn rtc_typed_xapu_connect(
    params: *const c_void,
    data: *mut c_void,
    handle_out: *mut *mut c_void,
) -> i32 {
    ensure_init();
    if !apu_bridge_enabled() {
        trace(&format!(
            "XApuConnect params={params:p} data={data:p} -> E_NOTIMPL (RTC_APU off)"
        ));
        return E_NOTIMPL;
    }
    if params.is_null() || data.is_null() || handle_out.is_null() {
        return E_POINTER;
    }
    if writable_len(data as usize, CONNECT_OUTPUT_BYTES) < CONNECT_OUTPUT_BYTES {
        return E_POINTER;
    }
    let input = read_bytes_guarded(params as usize, CONNECT_INPUT_BYTES);
    if input.len() < CONNECT_INPUT_BYTES {
        return E_POINTER;
    }
    let base_len = rd32(&input, INPUT_BASE_DATA_LENGTH) as usize;
    let options = rd32(&input, INPUT_OPTIONS);
    if base_len == 0 {
        trace(&format!(
            "XApuConnect input={} -> E_INVALIDARG (baseDataLength=0)",
            hex(&input)
        ));
        return E_INVALIDARG;
    }
    let (process_type, max_streams, max_queued, max_frame_out) =
        (rd32(&input, 0), rd32(&input, 4), rd32(&input, 8), rd32(&input, 16));
    if xapu_pipeline_enabled()
        && (!(1..=3).contains(&process_type)
            || !(1..=500).contains(&max_streams)
            || !(1..=16).contains(&max_queued)
            || (process_type != 1 && ![256, 480, 512, 960, 1024].contains(&max_frame_out)))
    {
        trace(&format!(
            "XApuConnect pt={process_type} streams={max_streams} queued={max_queued} frames={max_frame_out} -> E_INVALIDARG"
        ));
        return E_INVALIDARG;
    }
    let want = round_page(base_len) + if bridge_on() { BRIDGE_TAIL } else { 0 };
    let base = VirtualAlloc(core::ptr::null_mut(), want, MEM_RESERVE_COMMIT, PAGE_READWRITE);
    if base.is_null() {
        trace(&format!(
            "XApuConnect baseDataLength={base_len:#x} -> E_OUTOFMEMORY (commit {want:#x})"
        ));
        return E_OUTOFMEMORY;
    }
    let event = if options & OPTION_RESULT_READY_EVENT != 0 {
        CreateEventW(core::ptr::null(), 1, 0, core::ptr::null())
    } else {
        core::ptr::null_mut()
    };
    let tail = base as usize + round_page(base_len);
    let handle = Box::into_raw(Box::new(Connection {
        base: base as usize,
        base_len,
        event: event as usize,
        options,
        process_type,
        max_streams,
        max_queued,
        max_frame_out,
        streams: HashMap::new(),
        results: VecDeque::new(),
        total_commands: 0,
        total_results: 0,
        tail,
        tail_len: if bridge_on() { BRIDGE_TAIL } else { 0 },
        tail_cursor: 0,
    })) as *mut c_void;
    core::ptr::write_unaligned(data as *mut u64, base as u64);
    core::ptr::write_unaligned((data as usize + 8) as *mut u64, event as u64);
    *handle_out = handle;
    LIVE.lock().unwrap_or_else(|e| e.into_inner()).push(handle as usize);

    // P-0031 B3: flush owed ACP results into the new connection.
    if bridge_on() {
        let owed = OWED.swap(0, std::sync::atomic::Ordering::SeqCst);
        if owed > 0 {
            let conn = &mut *(handle as *mut Connection);
            for _ in 0..owed {
                let r = synth_result(conn);
                conn.results.push_back(r);
            }
            if conn.event != 0 {
                SetEvent(conn.event as *mut c_void);
            }
            trace(&format!(
                "BRIDGE flush tid={} owed={owed} -> queue={} handle={handle:p} tail={tail:#x}",
                GetCurrentThreadId(),
                conn.results.len()
            ));
        }
    }
    trace(&format!(
        "XApuConnect input={} baseData={base:p} len={base_len:#x} event={event:p} options={options:#x} pt={process_type} streams={max_streams} queued={max_queued} frames={max_frame_out} handle={handle:p} -> S_OK (DIAG silent-audio, decode not emulated)",
        hex(&input)
    ));
    S_OK
}

#[cfg(windows)]
#[no_mangle]
pub unsafe extern "system" fn rtc_typed_xapu_disconnect(handle: *mut c_void) -> i32 {
    ensure_init();
    if !apu_bridge_enabled() {
        return E_NOTIMPL;
    }
    if handle.is_null() {
        return E_POINTER;
    }
    let c = &*(handle as *const Connection);
    if xapu_pipeline_enabled() && !c.results.is_empty() {
        trace(&format!(
            "XApuDisconnect handle={handle:p} pending_results={} -> XAPU_E_PENDING_RESULTS",
            c.results.len()
        ));
        return XAPU_E_PENDING_RESULTS;
    }
    let base = c.base;
    let base_len = c.base_len;
    let event = c.event;
    // Unlist under the lock and keep it until the memory is gone: a concurrent owe() push
    // holds the same lock, so it can never write into a freed Connection.
    let mut live = LIVE.lock().unwrap_or_else(|e| e.into_inner());
    live.retain(|h| *h != handle as usize);
    if base != 0 {
        VirtualFree(base as *mut c_void, 0, MEM_RELEASE);
    }
    if event != 0 {
        CloseHandle(event as *mut c_void);
    }
    drop(Box::from_raw(handle as *mut Connection));
    trace(&format!(
        "XApuDisconnect handle={handle:p} base={base:#x} len={base_len:#x} event={event:#x} -> S_OK (released)"
    ));
    S_OK
}

unsafe fn build_activate_result(c: &mut Connection, stream: u32, cmd: *mut c_void) -> ([u8; RESULT_BYTES], i32) {
    let b = read_bytes_guarded(cmd as usize, ACTIVATE_BYTES);
    if b.len() < ACTIVATE_BYTES {
        return (zero_result(), E_INVALIDARG);
    }
    let channels = rd32(&b, 24);
    let proc_len = rd32(&b, 44) as u64;
    let proc_buf = rd64(&b, 48);
    if !(1..=2).contains(&channels) {
        return (zero_result(), E_INVALIDARG);
    }
    if c.process_type != 1 && (proc_len % 16 != 0 || proc_buf % 16 != 0 || !in_base(c, proc_buf, proc_len)) {
        return (zero_result(), E_INVALIDARG);
    }
    let s = c.streams.entry(stream).or_insert(Stream { channels: 1, start_pitch: 1.0, active: false, pending: 0 });
    s.channels = channels;
    s.start_pitch = rd32f(&b, 40);
    s.active = true;
    let mut r = echo_only_result(&b[..CMD_ID_BYTES]);
    wr32(&mut r, 24, ST_OUTPUT_READY);
    wr32(&mut r, 44, S_OK as u32);
    wr32f(&mut r, 64, s.start_pitch);
    (r, S_OK)
}

unsafe fn build_process_result(c: &mut Connection, stream: u32, cmd: *mut c_void) -> ([u8; RESULT_BYTES], i32) {
    let b = read_bytes_guarded(cmd as usize, PROCESS_BYTES);
    if b.len() < PROCESS_BYTES {
        return (zero_result(), E_INVALIDARG);
    }
    let first_frame = rd32(&b, 32);
    let frame_req = rd32(&b, 36);
    let in_len = rd32(&b, 40) as u64;
    let in_ptr = rd64(&b, 44);
    let max_out = rd32(&b, 52) as u64;
    let out_ptr = rd64(&b, 56);
    let target_pitch = rd32f(&b, 28);

    if in_len % 16 != 0 || max_out % 16 != 0 || in_ptr % 16 != 0 || out_ptr % 16 != 0 {
        return (zero_result(), E_INVALIDARG);
    }
    if !in_base(c, in_ptr, in_len) || !in_base(c, out_ptr, max_out) {
        trace("XApuProcess buffer OUTSIDE baseData -> E_INVALIDARG");
        return (zero_result(), E_INVALIDARG);
    }
    let ch = c.streams.get(&stream).map(|s| s.channels).unwrap_or(1) as u64;

    let cap_frames = max_out / (ch * 4);
    let mut frames: u64 = if c.process_type == 1 { 960 } else { c.max_frame_out as u64 };
    if frame_req != NO_TRUNCATION {
        frames = frames.min(frame_req as u64);
    }
    frames = frames.min(cap_frames);
    if first_frame > 0 {
        frames = 0;
    }
    let out_len = (frames * ch * 4) as u32;

    if out_len > 0 {
        if writable_len(out_ptr as usize, out_len as usize) < out_len as usize {
            return (zero_result(), XAPU_E_PROCESSING_ERROR);
        }
        core::ptr::write_bytes(out_ptr as *mut u8, 0, out_len as usize);
    }

    let mut r = echo_only_result(&b[..CMD_ID_BYTES]);
    wr32(&mut r, 24, ST_OUTPUT_READY);
    wr64(&mut r, 28, 0);
    wr64(&mut r, 36, 1);
    wr32(&mut r, 44, S_OK as u32);
    wr32(&mut r, 48, frames as u32);
    wr32(&mut r, 52, out_len);
    wr64(&mut r, 56, out_ptr);
    wr32f(&mut r, 64, if c.process_type == 1 { 1.0 } else { target_pitch });
    wr32(&mut r, 68, in_len as u32);
    wr64(&mut r, 72, in_ptr);
    (r, S_OK)
}

#[cfg(windows)]
#[no_mangle]
pub unsafe extern "system" fn rtc_typed_xapu_enqueue_command(
    handle: *mut c_void,
    command: *mut c_void,
    total_out: *mut u32,
) -> i32 {
    ensure_init();
    if !apu_bridge_enabled() || !xapu_pipeline_enabled() {
        return E_NOTIMPL;
    }
    if handle.is_null() || command.is_null() {
        return E_POINTER;
    }
    let c = &mut *(handle as *mut Connection);

    let head = read_bytes_guarded(command as usize, CMD_ID_BYTES);
    if head.len() < CMD_ID_BYTES {
        return E_INVALIDARG;
    }
    let typ = rd32(&head, 0);
    let stream = rd32(&head, 4);
    let options = rd32(&head, 12);
    if stream >= c.max_streams {
        return XAPU_E_INVALID_STREAM;
    }
    if !(1..=5).contains(&typ) || typ == 4 {
        return XAPU_E_INVALID_COMMAND;
    }
    let pending = c.streams.entry(stream).or_insert(Stream { channels: 1, start_pitch: 1.0, active: false, pending: 0 }).pending;
    if pending >= c.max_queued {
        return XAPU_E_QUEUE_FULL;
    }

    let (res, hr) = match typ {
        1 => build_activate_result(c, stream, command),
        3 => build_process_result(c, stream, command),
        _ => (echo_only_result(&head), S_OK),
    };
    if hr != S_OK {
        return hr;
    }

    if let Some(s) = c.streams.get_mut(&stream) {
        s.pending += 1;
    }
    c.total_commands = c.total_commands.wrapping_add(1);
    c.results.push_back(res);
    if !total_out.is_null() && writable_len(total_out as usize, 4) == 4 {
        core::ptr::write_unaligned(total_out, c.total_commands);
    }
    if options & OPT_SIGNAL_ON_COMPLETION != 0 && c.event != 0 {
        SetEvent(c.event as *mut c_void);
    }
    trace(&format!(
        "XApuEnqueue type={typ} stream={stream} seq={} ctx={:#x} -> S_OK total={}",
        rd32(&head, 8),
        rd64(&head, 16),
        c.total_commands
    ));
    S_OK
}

#[cfg(windows)]
#[no_mangle]
pub unsafe extern "system" fn rtc_typed_xapu_dequeue_result(
    handle: *mut c_void,
    result: *mut c_void,
) -> i32 {
    ensure_init();
    if !apu_bridge_enabled() || !xapu_pipeline_enabled() {
        return E_NOTIMPL;
    }
    if handle.is_null() || result.is_null() {
        return E_POINTER;
    }
    if writable_len(result as usize, RESULT_BYTES) < RESULT_BYTES {
        return E_POINTER;
    }
    let c = &mut *(handle as *mut Connection);
    let r = match c.results.pop_front() {
        Some(r) => r,
        None if bridge_on() => synth_result(c), // endless dry stream
        None => return XAPU_E_PENDING_RESULTS,
    };
    core::ptr::copy_nonoverlapping(r.as_ptr(), result as *mut u8, RESULT_BYTES);
    c.total_results = c.total_results.wrapping_add(1);
    let stream = rd32(&r, 4);
    if let Some(s) = c.streams.get_mut(&stream) {
        s.pending = s.pending.saturating_sub(1);
    }
    trace(&format!(
        "XApuDequeue tid={} stream={stream} frames={} bytes={} out={:#x} ctx={:#x} -> S_OK",
        GetCurrentThreadId(),
        rd32(&r, 48),
        rd32(&r, 52),
        rd64(&r, 56),
        rd64(&r, 16)
    ));
    S_OK
}

#[cfg(windows)]
#[no_mangle]
pub unsafe extern "system" fn rtc_typed_xapu_get_result_count(
    handle: *mut c_void,
    total_out: *mut u32,
) -> u32 {
    ensure_init();
    if handle.is_null() {
        return 0;
    }
    let c = &*(handle as *const Connection);
    if !total_out.is_null() && writable_len(total_out as usize, 4) == 4 {
        core::ptr::write_unaligned(total_out, c.total_results);
    }
    let mut n = c.results.len() as u32;
    if n == 0 && bridge_on() {
        n = 1; // endless dry stream: a real decode server always has output pending
    }
    if n == 0 {
        trace(&format!("XApuGetResultCount handle={handle:p} -> 0 (no pending result)"));
    }
    n
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn connect_layout_offsets_match_the_header() {
        assert_eq!(CONNECT_INPUT_BYTES, 6 * 4);
        assert_eq!(INPUT_BASE_DATA_LENGTH, 12);
        assert_eq!(INPUT_OPTIONS, 20);
        assert_eq!(CONNECT_OUTPUT_BYTES, 16);
        assert_eq!(round_page(1), PAGE);
        assert_eq!(round_page(PAGE), PAGE);
        assert_eq!(round_page(PAGE + 1), 2 * PAGE);
    }

    #[test]
    fn layouts_match_mf_x_xapu_h() {
        assert_eq!(CMD_ID_BYTES, 24);
        assert_eq!(ACTIVATE_BYTES, 24 + 4 + 4 + 8 + 4 + 4 + 8); // 56
        assert_eq!(PROCESS_BYTES, 24 + 4 + 4 + 4 + 4 + 4 + 8 + 4 + 8); // 64
        assert_eq!(RESULT_BYTES, 24 + 4 + 8 + 8 + 4 + 4 + 4 + 8 + 4 + 4 + 8); // 80
    }

    #[test]
    fn result_echoes_context_and_pointers() {
        let mut id = [0u8; CMD_ID_BYTES];
        id[16..24].copy_from_slice(&0xDEAD_BEEF_1234_5678u64.to_le_bytes());
        let r = echo_only_result(&id);
        assert_eq!(&r[16..24], &0xDEAD_BEEF_1234_5678u64.to_le_bytes());
    }

    fn dummy_conn_with_tail() -> Connection {
        Connection {
            base: 0x10000,
            base_len: 0x1000,
            event: 0,
            options: 0,
            process_type: 1,
            max_streams: 1,
            max_queued: 1,
            max_frame_out: 0,
            streams: HashMap::new(),
            results: VecDeque::new(),
            total_commands: 0,
            total_results: 0,
            tail: 0x11000,
            tail_len: BRIDGE_TAIL,
            tail_cursor: 0,
        }
    }

    #[test]
    fn in_base_rejects_outside_and_null() {
        let c = dummy_conn_with_tail();
        assert!(in_base(&c, 0x10000, 0x100));
        assert!(!in_base(&c, 0, 0x100));
        assert!(!in_base(&c, 0x11000, 0x100));
    }

    #[test]
    fn synth_pointers_nonzero_and_inside_tail() {
        let mut c = dummy_conn_with_tail();
        let r = unsafe { synth_result(&mut c) };
        let out = u64::from_le_bytes(r[56..64].try_into().unwrap());
        let inp = u64::from_le_bytes(r[72..80].try_into().unwrap());
        assert_ne!(out, 0);
        assert_ne!(inp, 0);
        assert!(out >= c.tail as u64 && out + BRIDGE_SLICE as u64 <= (c.tail + c.tail_len) as u64);
        assert_eq!(u32::from_le_bytes(r[44..48].try_into().unwrap()), 0); // S_OK
    }

    #[test]
    fn tail_never_overlaps_title_base_data() {
        let c = dummy_conn_with_tail();
        assert!(c.tail >= c.base + c.base_len);
    }
}