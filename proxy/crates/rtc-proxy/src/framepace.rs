
use core::ffi::c_void;
use std::sync::atomic::{AtomicBool, Ordering::Relaxed};
use std::sync::{Mutex, OnceLock};
use std::time::{Duration, Instant};

use crate::devwrap::log;

const S_OK: i32 = 0;
const S_FALSE: i32 = 1;
const E_NOTIMPL: i32 = 0x8000_4001u32 as i32;
const TOKEN_ON_TIMEOUT: u32 = 2;

pub const SLOT_SET_FRAME_INTERVAL: usize = 78;
pub const SLOT_SCHEDULE_FRAME_EVENT: usize = 79;
pub const SLOT_WAIT_FRAME_EVENT: usize = 80;
pub const MAX_RECORDED_EVENTS: usize = 256;

pub const EVENT_ORIGIN: u32 = 0;
pub const EVENT_DISPLAY_VBLANK: u32 = 1;
pub const EVENT_DISPLAY_FLIP: u32 = 2;

#[derive(Clone, Copy, Debug, PartialEq, Eq, PartialOrd, Ord)]
pub enum Level {
    Off = 0,
    Intervals = 1,
    IntervalsAndWaitTrace = 2,
}

impl Level {
    pub fn parse(value: Option<&str>) -> Level {
        match value.map(str::trim) {
            Some("1") => Level::Intervals,
            Some("2") => Level::IntervalsAndWaitTrace,
            _ => Level::Off,
        }
    }
}

pub fn level() -> Level {
    static LEVEL: OnceLock<Level> = OnceLock::new();
    *LEVEL.get_or_init(|| {
        let v = std::env::var("RTC_FRAMEPACE_X")
            .or_else(|_| std::env::var("BRIDGE_FRAMEPACE_X"))
            .ok();
        Level::parse(v.as_deref())
    })
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct Interval {
    pub output: usize,
    pub length_us: u32,
    pub period: u32,
    pub flags: u32,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct FrameEvent {
    pub event_type: u32,
    pub offset_us: u32,
    pub params: usize,
    pub flags: u32,
}

#[derive(Debug, Default)]
pub struct State {
    pub interval: Option<Interval>,
    pub start: Option<Instant>,
    pub first: u64,
    pub frame: u64,
    pub last: [u64; 3],
    pub events: Vec<FrameEvent>,
    pub dropped_events: u64,
    pub wait_calls: u64,
}

fn hz_text(length_us: u32) -> String {
    if length_us == 0 {
        "n/a Hz".to_string()
    } else {
        format!("{:.2} Hz", 1_000_000.0 / length_us as f64)
    }
}

fn event_name(t: u32) -> &'static str {
    match t {
        EVENT_ORIGIN => "ORIGIN",
        EVENT_DISPLAY_VBLANK => "DISPLAY_VBLANK",
        EVENT_DISPLAY_FLIP => "DISPLAY_FLIP",
        _ => "UNKNOWN",
    }
}

pub fn set_frame_interval(st: &mut State, level: Level, iv: Interval) -> (i32, String) {
    let head = format!(
        "FRAME slot=0x4e SetFrameIntervalX(HYPOTHESIS) output=0x{:x} length_us={} third={} flags=0x{:x}",
        iv.output, iv.length_us, iv.period, iv.flags
    );
    if level < Level::Intervals {
        return (E_NOTIMPL, format!("{head} -> 0x{:x} (control off)", E_NOTIMPL as u32));
    }
    st.interval = Some(iv);
    // A new interval starts from now, after the last tick handed out (larp set_interval).
    st.first = st.last.iter().copied().max().unwrap_or(0);
    st.start = Some(Instant::now());

    (S_OK, format!("{head} -> 0x0 ({})", hz_text(iv.length_us)))
}

pub fn schedule_frame_event(st: &mut State, level: Level, ev: FrameEvent) -> (i32, String) {
    let head = format!(
        "FRAME slot=0x4f ScheduleFrameEventX(HYPOTHESIS) type={} ({}) offset_us={} params=0x{:x} flags=0x{:x}",
        ev.event_type, event_name(ev.event_type), ev.offset_us, ev.params, ev.flags
    );
    if level < Level::Intervals {
        return (E_NOTIMPL, format!("{head} -> 0x{:x} (control off)", E_NOTIMPL as u32));
    }
    if st.events.len() >= MAX_RECORDED_EVENTS {
        st.dropped_events += 1;
    } else {
        st.events.push(ev);
    }
    (S_OK, format!("{head} -> 0x0"))
}

pub fn wait_frame_event(st: &mut State, level: Level, kind: u32, timeout_ms: u32, flags: u32) -> (i32, Option<String>, u64) {
    st.wait_calls += 1;
    if level < Level::Intervals {
        return (E_NOTIMPL, None, st.frame);
    }
    // Console frame clock (larp frame::wait): absolute ticks, one event per tick per
    // kind, token = consecutive frame count for the origin event.
    let interval_us = st.interval.map(|i| i.length_us as u64).filter(|v| *v > 0).unwrap_or(16_667);
    let start = *st.start.get_or_insert_with(Instant::now);
    let elapsed = start.elapsed().as_micros() as u64;
    let ki = (kind as usize).min(2);
    let mut tick = (st.first + elapsed / interval_us + 1).max(st.last[ki] + 1);
    let mut wait = (tick - st.first) * interval_us;
    let limit = timeout_ms as u64 * 1000;
    // A blocking wait for an event that has passed since the last wait ended at once.
    if wait <= limit && tick > st.last[ki] + 1 {
        tick -= 1;
        wait = 0;
    }
    let hr;
    if wait > limit {
        std::thread::sleep(Duration::from_micros(limit));
        hr = S_FALSE;
    } else {
        std::thread::sleep(Duration::from_micros(wait));
        st.last[ki] = tick;
        hr = S_OK;
    }
    let origin = kind == EVENT_ORIGIN;
    let mut token = st.frame;
    if origin && (hr == S_OK || flags & TOKEN_ON_TIMEOUT != 0) {
        st.frame += 1;
        token = st.frame;
    }
    static FIRST_TICK: AtomicBool = AtomicBool::new(false);
    let marker = if FIRST_TICK.swap(true, Relaxed) { "" } else { "E1K firsttick " };
    let line = (level >= Level::IntervalsAndWaitTrace || !marker.is_empty()).then(|| {
        format!(
            "{marker}t_ms={} FRAME slot=0x50 WaitFrameEventX kind={kind} period_us={interval_us} timeout_ms={timeout_ms} flags={flags:#x} call#{} token={token} hr={hr:#x}",
            crate::typed_common::tick_ms(),
            st.wait_calls
        )
    });
    (hr, line, token)
}

#[link(name = "kernel32")]
unsafe extern "system" {
    fn QueryPerformanceCounter(value: *mut i64) -> i32;
    fn QueryPerformanceFrequency(value: *mut i64) -> i32;
}

fn frame_token(period_us: u64) -> u64 {
    static BASE: OnceLock<i64> = OnceLock::new();
    let mut freq = 0i64;
    let mut now = 0i64;
    unsafe {
        QueryPerformanceFrequency(&mut freq);
        QueryPerformanceCounter(&mut now);
    }
    if freq <= 0 {
        return 1;
    }
    let base = *BASE.get_or_init(|| now);
    ((now - base) as u128 * 1_000_000 / (freq as u128 * period_us as u128)) as u64 + 1
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum PacePlan {
    NotSet,

    Sync(u32),
    Unrepresentable { ratio_milli: u32 },
}

pub fn plan_for(interval: Option<Interval>, refresh_mhz: u32) -> PacePlan {
    let Some(iv) = interval else { return PacePlan::NotSet };
    if refresh_mhz == 0 {
        return PacePlan::Unrepresentable { ratio_milli: 0 };
    }
    let ratio_milli = ((iv.length_us as u64 * refresh_mhz as u64 + 500_000) / 1_000_000) as u32;
    let nearest = (ratio_milli + 500) / 1000;
    let err = ratio_milli.abs_diff(nearest * 1000);
    if (1..=4).contains(&nearest) && err <= 50 {
        PacePlan::Sync(nearest)
    } else {
        PacePlan::Unrepresentable { ratio_milli }
    }
}

static STATE: Mutex<State> = Mutex::new(State {
    interval: None,
    start: None,
    first: 0,
    frame: 0,
    last: [0; 3],
    events: Vec::new(),
    dropped_events: 0,
    wait_calls: 0,
});
static SINK: OnceLock<fn(&str)> = OnceLock::new();

pub fn set_log_sink(f: fn(&str)) -> bool {
    SINK.set(f).is_ok()
}

fn emit(line: &str) {
    match SINK.get() {
        Some(f) => f(line),
        None => log(line),
    }
}

fn with_state<R>(f: impl FnOnce(&mut State) -> R) -> R {
    let mut guard = STATE.lock().unwrap_or_else(|e| e.into_inner());
    f(&mut guard)
}

pub fn recorded_interval() -> Option<Interval> {
    with_state(|s| s.interval)
}

pub extern "system" fn slot78_set_frame_interval(
    _this: *mut c_void,
    output: *mut c_void,
    length_us: u32,
    period: u32,
    flags: u32,
) -> i32 {
    let iv = Interval { output: output as usize, length_us, period, flags };
    let (hr, line) = with_state(|s| set_frame_interval(s, level(), iv));
    emit(&line);
    hr
}

pub extern "system" fn slot79_schedule_frame_event(
    _this: *mut c_void,
    event_type: u32,
    offset_us: u32,
    params: *const c_void,
    flags: u32,
) -> i32 {
    let ev = FrameEvent { event_type, offset_us, params: params as usize, flags };
    let (hr, line) = with_state(|s| schedule_frame_event(s, level(), ev));
    emit(&line);
    hr
}

pub extern "system" fn slot80_wait_frame_event(
    _this: *mut c_void,
    event_type: u32,
    timeout_ms: u32,
    _ancillary: *const c_void,
    flags: u32,
    token: *mut u64,
) -> i32 {
    let (hr, line, value) = with_state(|s| wait_frame_event(s, level(), event_type, timeout_ms, flags));
    let write_token = event_type == EVENT_ORIGIN && (hr == S_OK || flags & TOKEN_ON_TIMEOUT != 0);
    if write_token && !token.is_null() && crate::devwrap::writable(token as usize, 8) {
        unsafe { *token = value };
    }
    if let Some(line) = line {
        emit(&line);
    }
    hr
}

pub fn install(mut set: impl FnMut(usize, usize)) {
    let lvl = level();
    log(&format!("FRAME opt-in level={lvl:?} (default Off)"));
    if lvl >= Level::Intervals {
        set(SLOT_SET_FRAME_INTERVAL, slot78_set_frame_interval as usize);
        set(SLOT_SCHEDULE_FRAME_EVENT, slot79_schedule_frame_event as usize);
        set(SLOT_WAIT_FRAME_EVENT, slot80_wait_frame_event as usize);
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    const IV: Interval = Interval { output: 0, length_us: 33333, period: 3, flags: 0 };

    #[test]
    fn strict_level_parse() {
        assert_eq!(Level::parse(None), Level::Off);
        assert_eq!(Level::parse(Some("0")), Level::Off);
        assert_eq!(Level::parse(Some("1")), Level::Intervals);
        assert_eq!(Level::parse(Some(" 2 ")), Level::IntervalsAndWaitTrace);
    }

    #[test]
    fn interval_and_event_stay_honest() {
        let mut st = State::default();
        assert_eq!(set_frame_interval(&mut st, Level::Off, IV).0, E_NOTIMPL);
        let (hr, line) = set_frame_interval(&mut st, Level::Intervals, IV);
        assert_eq!(hr, S_OK);
        assert!(line.contains("length_us=33333") && line.contains("third=3"));
        let ev = FrameEvent { event_type: EVENT_DISPLAY_FLIP, offset_us: 0, params: 0, flags: 0 };
        let (hr, line) = schedule_frame_event(&mut st, Level::Intervals, ev);
        assert_eq!(hr, S_OK);
        assert!(line.contains("DISPLAY_FLIP"));
    }

    #[test]
    fn frame_clock_advances_and_off_stays_honest() {
        let mut st = State::default();
        for lvl in [Level::Off] {
            assert_eq!(wait_frame_event(&mut st, lvl, EVENT_ORIGIN, 0, 0).0, E_NOTIMPL);
        }
        let (hr, line, token) = wait_frame_event(&mut st, Level::Intervals, EVENT_ORIGIN, 100, 0);
        assert_eq!(hr, S_OK);
        assert!(token >= 1);
        assert!(line.unwrap().contains("token="));
        assert_eq!(st.wait_calls, 2);
    }

    #[test]
    fn event_buffer_is_bounded() {
        let mut st = State::default();
        let ev = FrameEvent { event_type: 0, offset_us: 0, params: 0, flags: 0 };
        for _ in 0..(MAX_RECORDED_EVENTS + 5) {
            schedule_frame_event(&mut st, Level::Intervals, ev);
        }
        assert_eq!(st.events.len(), MAX_RECORDED_EVENTS);
        assert_eq!(st.dropped_events, 5);
    }

    #[test]
    fn present_plan_uses_present_sync_interval() {
        assert_eq!(plan_for(None, 60_000), PacePlan::NotSet);
        assert_eq!(plan_for(Some(IV), 60_000), PacePlan::Sync(2));
        assert_eq!(plan_for(Some(IV), 120_000), PacePlan::Sync(4));
        assert_eq!(plan_for(Some(IV), 30_000), PacePlan::Sync(1));
        assert!(matches!(plan_for(Some(IV), 144_000), PacePlan::Unrepresentable { .. }));
    }
}
