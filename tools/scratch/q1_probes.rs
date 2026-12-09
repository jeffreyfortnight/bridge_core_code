// J9h offline probes (external pack #2 Q1 candidates a-d + null SRV + SRV cast).
// Real PC device only, no game. Each candidate runs as its own process invocation
// (arg1) so a driver crash/removal in one cannot poison the others.
// Build: rustc -O tools/scratch/q1_probes.rs -o tools/scratch/q1_probes.exe
// Run:   q1_probes.exe <a|b|c|d|nullsrv|cast|heapstart>
#![allow(non_snake_case, dead_code, improper_ctypes, unsafe_op_in_unsafe_fn)]

use std::ffi::c_void;
use std::ptr::null_mut;

#[link(name = "d3d12")]
unsafe extern "system" {
    fn D3D12CreateDevice(adapter: *mut c_void, min_fl: u32, iid: *const Guid, out: *mut *mut c_void) -> i32;
    fn D3D12GetDebugInterface(iid: *const Guid, out: *mut *mut c_void) -> i32;
    fn VirtualAlloc(base: *mut c_void, size: usize, ty: u32, prot: u32) -> *mut c_void;
    fn Sleep(ms: u32);
}

const IID_INFOQ1: Guid = Guid { d1: 0x2852_dd88, d2: 0xb484, d3: 0x4c0c, d4: [0xb6, 0xb1, 0x67, 0x16, 0x85, 0x00, 0xe6, 0x00] };
const IID_DEVICE3: Guid = Guid { d1: 0x81da_dc15, d2: 0x2bad, d3: 0x4392, d4: [0x93, 0xc5, 0x10, 0x13, 0x45, 0xc4, 0xaa, 0x98] };
const IID_HEAPOBJ: Guid = Guid { d1: 0x6b3b_2502, d2: 0x6e51, d3: 0x45b3, d4: [0x90, 0xee, 0x98, 0x84, 0x26, 0x5e, 0x8d, 0xf3] };
const IID_DRED_SETTINGS1: Guid = Guid { d1: 0xdbd5_ae51, d2: 0x3317, d3: 0x4f0a, d4: [0xad, 0xf9, 0x1d, 0x7c, 0xed, 0xca, 0xae, 0x0b] };
const IID_DRED_DATA1: Guid = Guid { d1: 0x9727_a022, d2: 0xcf1d, d3: 0x4dda, d4: [0x9e, 0xba, 0xef, 0xfa, 0x65, 0x3f, 0xc5, 0x06] };

fn qi(p: *mut c_void, iid: &Guid) -> (i32, *mut c_void) {
    unsafe {
        let v = *(p as *const *const usize);
        let f: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*v);
        let mut out = null_mut();
        let hr = f(p, iid, &mut out);
        (hr, out)
    }
}

fn infoq_mode(dev: *mut c_void) {
    let (hr, ptr) = qi(dev, &IID_INFOQ1);
    println!("QI ID3D12InfoQueue1 (no debug layer): hr={hr:#x} ptr={ptr:p}");
    println!("reason={:#x}", reason(dev));
}

fn dred_mode() {
    unsafe {
        let mut settings: *mut c_void = null_mut();
        let hr = D3D12GetDebugInterface(&IID_DRED_SETTINGS1, &mut settings);
        println!("D3D12GetDebugInterface(Settings1): hr={hr:#x} ptr={settings:p}");
        let dev = device();
        let (hr2, ptr2) = qi(dev, &IID_DRED_DATA1);
        println!("QI DeviceRemovedExtendedData1 on device: hr={hr2:#x} ptr={ptr2:p}");
        if !settings.is_null() { release(settings); }
        if !ptr2.is_null() { release(ptr2); }
        release(dev);
    }
}

#[repr(C)]
#[derive(Clone, Copy)]
struct Guid { d1: u32, d2: u16, d3: u16, d4: [u8; 8] }

const IID_DEVICE: Guid = Guid { d1: 0x1898_19f1, d2: 0x1db6, d3: 0x4b57, d4: [0xbe, 0x54, 0x18, 0x21, 0x33, 0x9b, 0x85, 0xf7] };
const IID_HEAP: Guid = Guid { d1: 0x8efb_471d, d2: 0x616c, d3: 0x4f49, d4: [0x90, 0xf7, 0x12, 0x7b, 0xb7, 0x63, 0xfa, 0x51] };
const IID_RESOURCE: Guid = Guid { d1: 0x6964_42be, d2: 0xa72e, d3: 0x4059, d4: [0xbc, 0x79, 0x5b, 0x5c, 0x98, 0x04, 0x0f, 0xad] };
const IID_FENCE: Guid = Guid { d1: 0x0a75_3dcf, d2: 0xc4d8, d3: 0x4b91, d4: [0xad, 0xf6, 0xbe, 0x5a, 0x60, 0xd9, 0x5a, 0x76] };
const IID_QUEUE: Guid = Guid { d1: 0x0ec8_70a6, d2: 0x5d7e, d3: 0x4c22, d4: [0x8c, 0xfc, 0x5b, 0xaa, 0xe0, 0x76, 0x16, 0xed] };

#[repr(C)]
#[derive(Clone, Copy)]
struct ResDesc {
    dimension: u32, alignment: u64, width: u64, height: u32,
    depth_or_array: u16, mip_levels: u16, format: u32,
    sample_count: u32, sample_quality: u32, layout: u32, flags: u32,
}

type CallDev = unsafe extern "system" fn(*mut c_void, *const u32, *const Guid, *mut *mut c_void) -> i32;
type GetReason = unsafe extern "system" fn(*mut c_void) -> i32;
type ViewFn = unsafe extern "system" fn(*mut c_void, *mut c_void, *const u32, usize);
type RelFn = unsafe extern "system" fn(*mut c_void) -> u32;

fn vt(p: *mut c_void, slot: usize) -> usize { unsafe { *(*(p as *const *const usize)).add(slot) } }
fn reason(dev: *mut c_void) -> i32 {
    unsafe { let f: GetReason = core::mem::transmute(vt(dev, 37)); f(dev) }
}
fn poll_removed(dev: *mut c_void, tag: &str) {
    for i in 0..200 {
        let r = reason(dev);
        if r != 0 { println!("[{tag}] REMOVED at +{}ms reason={r:#010x}", i * 5); return; }
        unsafe { Sleep(5) };
    }
    println!("[{tag}] no removal in 1s");
}
fn release(p: *mut c_void) {
    if !p.is_null() { unsafe { let f: RelFn = core::mem::transmute(vt(p, 2)); f(p); } }
}
fn device() -> *mut c_void {
    unsafe {
        let mut dev = null_mut();
        let hr = D3D12CreateDevice(null_mut(), 0xC000, &IID_DEVICE, &mut dev);
        println!("device hr={hr:#x}");
        assert!(hr >= 0 && !dev.is_null());
        dev
    }
}
fn make_heap(dev: *mut c_void, ty: u32, num: u32) -> (*mut c_void, usize, usize) {
    unsafe {
        let hd: [u32; 4] = [ty, num, if ty <= 1 { 1 } else { 0 }, 1];
        let f: CallDev = core::mem::transmute(vt(dev, 14));
        let mut heap = null_mut();
        let hr = f(dev, hd.as_ptr(), &IID_HEAP, &mut heap);
        println!("heap ty={ty} num={num} hr={hr:#x}");
        assert!(hr >= 0 && !heap.is_null());
        let get_inc: unsafe extern "system" fn(*mut c_void, u32) -> u32 = core::mem::transmute(vt(dev, 15));
        let inc = get_inc(dev, ty) as usize;
        // Q2 ABI: GetCPUDescriptorHandleForHeapStart (heap slot 9) takes out in RDX.
        let hvt = *(heap as *const *const usize);
        let bytes = std::slice::from_raw_parts(*hvt.add(9) as *const u8, 16);
        println!("heap slot9 first bytes: {:02x?}", bytes);
        let get_cpu: unsafe extern "system" fn(*mut c_void, *mut u64) -> *mut c_void =
            core::mem::transmute(*hvt.add(9));
        let mut start: u64 = 0;
        get_cpu(heap, &mut start);
        println!("heap cpu start={start:#x} inc={inc}");
        (heap, start as usize, inc)
    }
}
fn make_heap2(dev: *mut c_void, ty: u32, num: u32) -> (*mut c_void, usize, usize) {
    // PC order: NumDescriptors, Type, Flags, NodeMask
    unsafe {
        let hd: [u32; 4] = [num, ty, if ty <= 1 { 1 } else { 0 }, 1];
        let f: CallDev = core::mem::transmute(vt(dev, 14));
        let mut heap = null_mut();
        let hr = f(dev, hd.as_ptr(), &IID_HEAP, &mut heap);
        println!("heap2 ty={ty} num={num} hr={hr:#x}");
        assert!(hr >= 0 && !heap.is_null());
        let get_inc: unsafe extern "system" fn(*mut c_void, u32) -> u32 = core::mem::transmute(vt(dev, 15));
        let inc = get_inc(dev, ty) as usize;
        let hvt = *(heap as *const *const usize);
        let get_cpu: unsafe extern "system" fn(*mut c_void, *mut u64) -> *mut c_void =
            core::mem::transmute(*hvt.add(9));
        let mut start: u64 = 0;
        get_cpu(heap, &mut start);
        println!("heap2 cpu start={start:#x} inc={inc}");
        (heap, start as usize, inc)
    }
}

fn tex2d(fmt: u32, flags: u32, layout: u32) -> ResDesc {
    ResDesc { dimension: 3, alignment: 0, width: 256, height: 256, depth_or_array: 1,
        mip_levels: 1, format: fmt, sample_count: 1, sample_quality: 0, layout, flags }
}
fn committed(dev: *mut c_void, d: &ResDesc, heap_flags: u32) -> (*mut c_void, i32) {
    unsafe {
        // heap props: type DEFAULT=1, cpu=0, pool=0, masks=1/1 (zero masks invalid here)
        let props: [u32; 5] = [1, 0, 0, 0, 0];
        let f: unsafe extern "system" fn(*mut c_void, *const u32, u32, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 27));
        let mut out = null_mut();
        let hr = f(dev, props.as_ptr(), heap_flags, d, 0, null_mut(), &IID_RESOURCE, &mut out);
        (out, hr)
    }
}

fn cand_a(dev: *mut c_void) {
    unsafe {
        // placed resource with mismatched clear format
        let props: [u32; 5] = [1, 0, 0, 0, 0];
        #[repr(C)] struct HeapDesc { size: u64, props: [u32; 5], alignment: u64, flags: u32 }
        let hd = HeapDesc { size: 64 << 20, props, alignment: 0, flags: 8 }; // ALLOW_ONLY_RT_DS_TEXTURES
        let create_heap: unsafe extern "system" fn(*mut c_void, *const HeapDesc, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 28));
        let mut heap = null_mut();
        let hr = create_heap(dev, &hd, &IID_HEAP, &mut heap);
        println!("createheap hr={hr:#x}");
        let d = tex2d(28, 1, 0); // R8G8B8A8_UNORM, RT
        #[repr(C)] struct Clear { format: u32, rgba: [f32; 4] }
        let bad = Clear { format: 42, rgba: [0.0; 4] }; // R32_UINT != resource format
        let place: unsafe extern "system" fn(*mut c_void, *mut c_void, u64, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 29));
        let mut res = null_mut();
        let hr = place(dev, heap, 0, &d, 0, &bad as *const Clear as *const c_void, &IID_RESOURCE, &mut res);
        println!("placed bad-clear hr={hr:#x} res={res:p}");
        poll_removed(dev, "clear-mismatch");
        release(res); release(heap);
    }
}

fn cand_b(dev: *mut c_void) {
    let (heap, start, inc) = make_heap(dev, 2, 16); // RTV heap type=2
    let rtv: ViewFn = unsafe { core::mem::transmute(vt(dev, 20)) };
    // (layout, flags, heap_flags, name): layout 3=64KB_STD_SWIZZLE, 1=ROW_MAJOR, 0=UNKNOWN
    let cases = [
        (3u32, 1u32, 0u32, "swizzle+rt"),
        (3, 0x10, 0x2, "swizzle+crossadapter"),
        (1, 0x10, 0x2, "rowmajor+crossadapter"),
        (0, 1, 0, "unknown+rt"),
    ];
    for (i, (layout, flags, hf, name)) in cases.iter().enumerate() {
        let d = tex2d(28, *flags, *layout);
        let (res, hr) = committed(dev, &d, *hf);
        println!("{name}: create hr={hr:#x} res={res:p}");
        if hr >= 0 && !res.is_null() {
            let vd: [u32; 6] = [28, 4, 0, 0, 0, 0]; // fmt, TEXTURE2D, mip0, plane0,...
            unsafe { rtv(dev, res, vd.as_ptr(), start + i * inc) };
            poll_removed(dev, name);
        }
        release(res);
    }
    release(heap);
}

fn cand_c(dev: *mut c_void) {
    let (heap, start, inc) = make_heap(dev, 2, 8); // RTV heap, 8 descriptors
    println!("inc_rtv={inc}");
    let (res, hr) = committed(dev, &tex2d(28, 1, 0), 0);
    println!("res hr={hr:#x}");
    let rtv: ViewFn = unsafe { core::mem::transmute(vt(dev, 20)) };
    let vd: [u32; 6] = [28, 4, 0, 0, 0, 0];
    for slot in 0..8 {
        unsafe { rtv(dev, res, vd.as_ptr(), start + slot * inc) };
    }
    println!("in-bounds writes done, reason={:#x}", reason(dev));
    // first OOB slot (index 8) with correct stride
    unsafe { rtv(dev, res, vd.as_ptr(), start + 8 * inc) };
    println!("oob slot8 done, reason={:#x}", reason(dev));
    poll_removed(dev, "heap-oob-correct-stride");
    // console-stride flavour: handle at +8*128 from base (title assumes 128B RTV stride?)
    unsafe { rtv(dev, res, vd.as_ptr(), start + 8 * 128) };
    println!("oob console128 done, reason={:#x}", reason(dev));
    poll_removed(dev, "heap-oob-console128");
    release(res); release(heap);
}

fn cand_d(dev: *mut c_void) {
    unsafe {
        let create_fence: unsafe extern "system" fn(*mut c_void, u64, u32, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 36));
        let mut fence = null_mut();
        let hr = create_fence(dev, 0, 0, &IID_FENCE, &mut fence);
        println!("fence hr={hr:#x}");
        // direct queue
        #[repr(C)] struct QDesc { ty: u32, prio: i32, flags: u32, node: u32 }
        let qd = QDesc { ty: 0, prio: 0, flags: 0, node: 0 };
        let create_q: unsafe extern "system" fn(*mut c_void, *const QDesc, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 8));
        let mut q = null_mut();
        let hr = create_q(dev, &qd, &IID_QUEUE, &mut q);
        println!("queue hr={hr:#x}");
        let qvt = *(q as *const *const usize);
        // ID3D12CommandQueue PC slots (SDK C vtbl): UpdateTileMappings8, CopyTileMappings9,
        // ExecuteCommandLists10, SetMarker11, BeginEvent12, EndEvent13, Signal14, Wait15.
        let signal: unsafe extern "system" fn(*mut c_void, *mut c_void, u64) -> i32 = core::mem::transmute(*qvt.add(14));
        let hr1 = signal(q, fence, 10);
        let hr2 = signal(q, fence, 5);
        println!("signal10 hr={hr1:#x} signal5(regress) hr={hr2:#x}");
        poll6(dev, "fence");
        release(fence); release(q);
    }
}

fn cand_nullsrv(dev: *mut c_void) {
    let (heap, start, inc) = make_heap(dev, 0, 128); // CBV_SRV_UAV
    let srv: ViewFn = unsafe { core::mem::transmute(vt(dev, 18)) };
    let mut slot = 0usize;
    for dim in [2u32, 4, 9, 8, 1] {
        let mut vd = [0u32; 10]; vd[0] = 42; vd[1] = dim; vd[2] = 0x1688; if dim >= 2 { vd[5] = 1; }
        unsafe { srv(dev, null_mut(), vd.as_ptr(), start + slot * inc) };
        println!("early fmt42 dim={dim} reason={:#x}", reason(dev));
        slot += 1;
    }
    for fmt in [120u32, 119, 115, 120, 119, 86] {
        let mut vd = [0u32; 8]; vd[0] = fmt; vd[1] = 4; vd[2] = 0x1688;
        unsafe { srv(dev, null_mut(), vd.as_ptr(), start + slot * inc) };
        println!("late fmt={fmt} dim4 reason={:#x}", reason(dev));
        slot += 1;
        if reason(dev) != 0 { println!("REMOVED at fmt={fmt}"); break; }
    }
    poll_removed(dev, "nullsrv");
    release(heap);
}

fn cand_cast(dev: *mut c_void) {
    // SRV format cast: R9G9B9E5_SHAREDEXP (67) SRV on R32_UINT (42) texture (VIctory #3795 shape, AMD there; NVIDIA here)
    let (heap, start, inc) = make_heap(dev, 0, 16);
    let (res, hr) = committed(dev, &tex2d(42, 0, 0), 0);
    println!("res42 hr={hr:#x}");
    let srv: ViewFn = unsafe { core::mem::transmute(vt(dev, 18)) };
    let mut vd = [0u32; 10]; vd[0] = 67; vd[1] = 4; vd[2] = 0x1688; vd[5] = 1;
    unsafe { srv(dev, res, vd.as_ptr(), start) };
    println!("srv fmt67 on res42 done reason={:#x}", reason(dev));
    poll_removed(dev, "cast67-on-42");
    // and the reverse-class: correctly typed SRV control
    let mut vd2 = [0u32; 8]; vd2[0] = 42; vd2[1] = 4; vd2[2] = 0x1688;
    unsafe { srv(dev, res, vd2.as_ptr(), start + inc) };
    println!("srv fmt42 control reason={:#x}", reason(dev));
    release(res); release(heap);
}

fn srvbuf(dev: *mut c_void) {
    let (heap, start, _inc) = make_heap(dev, 0, 8);
    let buf = ResDesc { dimension: 1, alignment: 0, width: 4096, height: 1, depth_or_array: 1, mip_levels: 1, format: 0, sample_count: 1, sample_quality: 0, layout: 1, flags: 0 };
    let (res, hr) = committed(dev, &buf, 0);
    println!("buf hr={hr:#x}");
    if res.is_null() { return; }
    let srv: ViewFn = unsafe { core::mem::transmute(vt(dev, 18)) };
    // BUFFER SRV: fmt=42(R32_UINT), dim=1, sh4=0x1688, FirstElement=0(u64), NumElements=16, Stride=4, Flags=0
    let vd: [u32; 9] = [42, 1, 0x1688, 0, 0, 0, 1024, 0, 0]; // pad@12, FirstElement u64@16, Num@24=16, Stride@28=4
    unsafe { srv(dev, res, vd.as_ptr(), start) };
    println!("srv buffer done reason={:#x}", reason(dev));
    poll_removed(dev, "srvbuf");
    release(res); release(heap);
}

fn cbvtest(dev: *mut c_void) {
    let (heap, start, _inc) = make_heap(dev, 0, 8);
    let buf = ResDesc { dimension: 1, alignment: 0, width: 4096, height: 1, depth_or_array: 1, mip_levels: 1, format: 0, sample_count: 1, sample_quality: 0, layout: 1, flags: 0 };
    let (res, hr) = committed(dev, &buf, 0);
    println!("buf hr={hr:#x}");
    if res.is_null() { return; }
    // GPU VA: ID3D12Resource slot 11 (by-value u64 return)
    let gpuva: u64 = unsafe {
        let rvt = *(res as *const *const usize);
        let f: unsafe extern "system" fn(*mut c_void) -> u64 = core::mem::transmute(*rvt.add(11));
        f(res)
    };
    println!("gpuva={gpuva:#x} reason={:#x}", reason(dev));
    let cbv_desc: [u64; 2] = [gpuva, 256];
    let cbv: unsafe extern "system" fn(*mut c_void, *const u64, usize) = unsafe { core::mem::transmute(vt(dev, 17)) };
    unsafe { cbv(dev, cbv_desc.as_ptr(), start) };
    println!("cbv done reason={:#x}", reason(dev));
    poll_removed(dev, "cbv");
    release(res); release(heap);
}

fn rtvtest(dev: *mut c_void) {
    let (heap, start, _inc) = make_heap(dev, 2, 8);
    let (res, hr) = committed(dev, &tex2d(28, 1, 0), 0);
    println!("res hr={hr:#x}");
    if res.is_null() { return; }
    let rtv: ViewFn = unsafe { core::mem::transmute(vt(dev, 20)) };
    let vd: [u32; 4] = [28, 4, 0, 0];
    unsafe { rtv(dev, res, vd.as_ptr(), start) };
    println!("rtv done reason={:#x}", reason(dev));
    poll_removed(dev, "rtv");
    release(res); release(heap);
}

fn dsv1(dev: *mut c_void, resfmt: u32, viewfmt: u32) {
    // depth resource needs ALLOW_DEPTH_STENCIL (flags=2), heap type DSV=3
    let (heap, start, _inc) = make_heap(dev, 3, 8);
    let (res, hr) = committed(dev, &tex2d(resfmt, 2, 0), 0);
    println!("res fmt={resfmt} hr={hr:#x}");
    if res.is_null() { return; }
    let dsv: ViewFn = unsafe { core::mem::transmute(vt(dev, 21)) };
    // DSV desc: Format@0, ViewDimension@4 (TEXTURE2D=3), Flags@8=0, MipSlice@12=0
    let vd: [u32; 4] = [viewfmt, 3, 0, 0];
    unsafe { dsv(dev, res, vd.as_ptr(), start) };
    println!("dsv fmt={viewfmt} on res fmt={resfmt} reason={:#x}", reason(dev));
    poll_removed(dev, "dsv1");
    release(res); release(heap);
}

fn heapstart(dev: *mut c_void) {
    let _ = make_heap(dev, 0, 8);
    println!("heapstart ok reason={:#x}", reason(dev));
}

fn null1(dev: *mut c_void, fmt: u32, dim: u32) {
    let (heap, start, _inc) = make_heap(dev, 0, 8);
    let srv: ViewFn = unsafe { core::mem::transmute(vt(dev, 18)) };
    let mut vd = [0u32; 10]; vd[0] = fmt; vd[1] = dim; vd[2] = 0x1688; if dim >= 2 { vd[5] = 1; }
    unsafe { srv(dev, null_mut(), vd.as_ptr(), start) };
    println!("nullsrv fmt={fmt} dim={dim} reason={:#x}", reason(dev));
    poll_removed(dev, "null1");
    release(heap);
}

fn cast2(dev: *mut c_void, resfmt: u32, srvfmt: u32) {
    let (heap, start, _inc) = make_heap(dev, 0, 8);
    let rflags = if [40u32,45,55,118,119,120,121,39,19,21,44,46].contains(&resfmt) { 2 } else { 1 };
    let (res, hr) = committed(dev, &tex2d(resfmt, rflags, 0), 0);
    println!("res fmt={resfmt} hr={hr:#x}");
    if res.is_null() { return; }
    // GetDesc on the resource (D3D12Core out-param convention: fn(this, out)).
    unsafe {
        let rvt = *(res as *const *const usize);
        let get_desc: unsafe extern "system" fn(*mut c_void, *mut u8) = core::mem::transmute(*rvt.add(10));
        let mut buf = [0u8; 72];
        get_desc(res, buf.as_mut_ptr());
        let u32at = |o: usize| (buf[o] as u32) | ((buf[o + 1] as u32) << 8) | ((buf[o + 2] as u32) << 16) | ((buf[o + 3] as u32) << 24);
        println!("getdesc dim={} fmt={} reason={:#x}", u32at(0), u32at(32), reason(dev));
    }
    let srv: ViewFn = unsafe { core::mem::transmute(vt(dev, 18)) };
    // (Removed J9h: diagnostic slot-8 GetDesc call with an 8-byte buffer wrote
    // 16 bytes and corrupted the stack — external pack #3 found this artifact.)
    unsafe {
        let dvt = *(dev as *const *const usize);
        for s in [17usize, 18, 20] {
            let f = *dvt.add(s) as *const u8;
            println!("dev slot{s} fn={f:p} bytes={:02x?}", std::slice::from_raw_parts(f, 16));
        }
    }
    let mut vd = [0u32; 10]; vd[0] = srvfmt; vd[1] = 4; vd[2] = 0x1688; vd[5] = 1; // MipLevels @20 (union @16)
    unsafe { srv(dev, res, vd.as_ptr(), start) };
    println!("srv fmt={srvfmt} on res fmt={resfmt} reason={:#x}", reason(dev));
    poll_removed(dev, "cast2");
    release(res); release(heap);
}

fn dred2() {
    unsafe {
        // Settings BEFORE device creation (documented requirement).
        let mut settings: *mut c_void = null_mut();
        let hr = D3D12GetDebugInterface(&IID_DRED_SETTINGS1, &mut settings);
        println!("settings1 hr={hr:#x} ptr={settings:p}");
        assert!(hr >= 0 && !settings.is_null());
        let svt = *(settings as *const *const usize);
        let set_bread: unsafe extern "system" fn(*mut c_void, u32) = core::mem::transmute(*(svt.add(3)));
        let set_pf: unsafe extern "system" fn(*mut c_void, u32) = core::mem::transmute(*(svt.add(4)));
        set_bread(settings, 2); // FORCED_ON
        set_pf(settings, 2);
        println!("dred forced on");
        let dev = device();
        // Invalid SRV cast to remove the device (fmt67 on R32_UINT resource).
        let (heap, start, _inc) = make_heap(dev, 0, 8);
        let (res, hr) = committed(dev, &tex2d(42, 1, 0), 0);
        println!("res hr={hr:#x}");
        let srv: ViewFn = core::mem::transmute(vt(dev, 18));
        let mut vd = [0u32; 10]; vd[0] = 67; vd[1] = 4; vd[2] = 0x1688; vd[5] = 1;
        srv(dev, res, vd.as_ptr(), start);
        println!("after invalid srv reason={:#x}", reason(dev));
        // ExtendedData1 outputs
        let (hr2, ptr2) = qi(dev, &IID_DRED_DATA1);
        println!("QI ExtData1 hr={hr2:#x} ptr={ptr2:p}");
        if !ptr2.is_null() {
            let evt = *(ptr2 as *const *const usize);
            // GetAutoBreadcrumbsOutput1 slot5: fn(this, out:*mut usize) -> hr
            let get_crumbs: unsafe extern "system" fn(*mut c_void, *mut usize) -> i32 =
                core::mem::transmute(*evt.add(5));
            let mut head: usize = 0;
            let hrc = get_crumbs(ptr2, &mut head);
            println!("GetAutoBreadcrumbsOutput1 hr={hrc:#x} head={head:#x}");
            let mut node = head;
            for i in 0..8 {
                if node == 0 { break; }
                let f = |off: usize| *(node as *const usize).add(off / 8);
                let rd32 = |off: usize| *((node + off) as *const u32);
                let name_a = f(0) as *const i8;
                let name_q = f(16) as *const i8;
                let n1 = if name_a.is_null() { String::new() } else { std::ffi::CStr::from_ptr(name_a).to_string_lossy().into_owned() };
                let n2 = if name_q.is_null() { String::new() } else { std::ffi::CStr::from_ptr(name_q).to_string_lossy().into_owned() };
                let cnt = rd32(48);
                let hist = f(64) as *const u32;
                let mut ops = String::new();
                if !hist.is_null() {
                    for k in 0..16 {
                        ops += &format!("{} ", *hist.add(k));
                    }
                }
                println!(" crumb[{i}] list={n1:?} queue={n2:?} count={cnt} hist=[{ops}]");
                node = f(72);
            }
            // GetPageFaultAllocationOutput1 slot6
            let get_pf: unsafe extern "system" fn(*mut c_void, *mut usize) -> i32 =
                core::mem::transmute(*evt.add(6));
            let mut pf = [0usize; 3];
            let hrp = get_pf(ptr2, pf.as_mut_ptr());
            println!("GetPageFaultAllocationOutput1 hr={hrp:#x} va={:#x} existing={:#x} freed={:#x}", pf[0], pf[1], pf[2]);
            release(ptr2);
        }
        release(res); release(heap); release(dev);
    }
}

fn align1(dev: *mut c_void, offset: u64, layout: u32) {
    unsafe {
        // Whole committed private allocation -> OpenExistingHeapFromAddress (Device3 slot 48).
        let mem = VirtualAlloc(null_mut(), 8 << 20, 0x1000, 0x04);
        println!("va mem={mem:p}");
        let mut dev3: *mut c_void = null_mut();
        let qvt = *(dev as *const *const usize);
        let qi: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*qvt);
        let hr = qi(dev, &IID_DEVICE3, &mut dev3);
        println!("QI Device3 hr={hr:#x} dev3={dev3:p}");
        if dev3.is_null() { return; }
        let d3vt = *(dev3 as *const *const usize);
        let open_addr: unsafe extern "system" fn(*mut c_void, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*d3vt.add(48));
        let mut heap = null_mut();
        let hr = open_addr(dev3, mem, &IID_HEAPOBJ, &mut heap);
        println!("OpenExistingHeapFromAddress hr={hr:#x} heap={heap:p}");
        if heap.is_null() { return; }
        let d = tex2d(28, 0x5, layout); // RT|UAV
        let place: unsafe extern "system" fn(*mut c_void, *mut c_void, u64, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 29));
        let mut res = null_mut();
        let hr = place(dev, heap, offset, &d, 0, null_mut(), &IID_RESOURCE, &mut res);
        println!("placed off={offset:#x} layout={layout} hr={hr:#x} res={res:p} reason={:#x}", reason(dev));
        if hr >= 0 && !res.is_null() {
            // SRV on the placed resource (the deferred-bind suspect)
            let (sheap, start, _inc) = make_heap(dev, 0, 8);
            let srv: ViewFn = core::mem::transmute(vt(dev, 18));
            let mut vd = [0u32; 10]; vd[0] = 28; vd[1] = 4; vd[2] = 0x1688; vd[5] = 1;
            srv(dev, res, vd.as_ptr(), start);
            println!("srv after placed reason={:#x}", reason(dev));
            poll_removed(dev, "align1-srv");
            release(sheap);
        } else {
            poll_removed(dev, "align1-nores");
        }
        release(res); release(heap); release(dev3);
    }
}

fn align2(dev: *mut c_void, offset: u64, layout: u32, fmt: u32, flags: u32) {
    extern "system" {
        fn CreateFileMappingW(f: *mut c_void, a: *const c_void, p: u32, hi: u32, lo: u32, n: *const u16) -> *mut c_void;
        fn CloseHandle(h: *mut c_void) -> i32;
    }
    unsafe {
        let sec = CreateFileMappingW(-1isize as *mut c_void, null_mut(), 0x0800_0004, 0, 8 << 20, null_mut()); // PAGE_READWRITE|SEC_COMMIT
        println!("section={sec:p}");
        if sec.is_null() { return; }
        let mut dev3: *mut c_void = null_mut();
        let qvt = *(dev as *const *const usize);
        let qi: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*qvt);
        let hr = qi(dev, &IID_DEVICE3, &mut dev3);
        println!("QI Device3 hr={hr:#x}");
        if dev3.is_null() { return; }
        let d3vt = *(dev3 as *const *const usize);
        let open_map: unsafe extern "system" fn(*mut c_void, *mut c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*d3vt.add(49));
        let mut heap = null_mut();
        let hr = open_map(dev3, sec, &IID_HEAPOBJ, &mut heap);
        println!("OpenExistingHeapFromFileMapping hr={hr:#x} heap={heap:p}");
        if heap.is_null() { return; }
        let d = tex2d(fmt, flags, layout);
        let place: unsafe extern "system" fn(*mut c_void, *mut c_void, u64, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 29));
        let mut res = null_mut();
        let hr = place(dev, heap, offset, &d, 0, null_mut(), &IID_RESOURCE, &mut res);
        println!("placed off={offset:#x} layout={layout} fmt={fmt} flags={flags:#x} hr={hr:#x} res={res:p} reason={:#x}", reason(dev));
        if hr >= 0 && !res.is_null() {
            let (sheap, start, _inc) = make_heap(dev, 0, 8);
            let srv: ViewFn = core::mem::transmute(vt(dev, 18));
            let mut vd = [0u32; 10]; vd[0] = fmt; vd[1] = 4; vd[2] = 0x1688; vd[5] = 1;
            srv(dev, res, vd.as_ptr(), start);
            println!("srv after placed reason={:#x}", reason(dev));
            poll_removed(dev, "align2-srv");
            release(sheap);
        } else {
            poll_removed(dev, "align2-nores");
        }
        release(res); release(heap); release(dev3);
        CloseHandle(sec);
    }
}

fn poll6(dev: *mut c_void, tag: &str) {
    for i in 0..600 {
        let r = reason(dev);
        if r != 0 {
            println!("[{tag}] REMOVED at +{}ms reason={r:#010x}", i * 10);
            return;
        }
        unsafe { Sleep(10) };
    }
    println!("[{tag}] no removal in 6s");
}

fn defer1(dev: *mut c_void) {
    extern "system" {
        fn CreateFileMappingW(f: *mut c_void, a: *const c_void, p: u32, hi: u32, lo: u32, n: *const u16) -> *mut c_void;
        fn MapViewOfFileEx(sec: *mut c_void, access: u32, off_hi: u32, off_lo: u32, size: usize, base: *mut c_void) -> *mut c_void;
        fn UnmapViewOfFileEx(addr: *const c_void, flags: u32) -> i32;
        fn CloseHandle(h: *mut c_void) -> i32;
    }
    unsafe {
        let sec = CreateFileMappingW(-1isize as *mut c_void, null_mut(), 0x0800_0004, 0, 8 << 20, null_mut()); // PAGE_READWRITE|SEC_COMMIT
        println!("section={sec:p}");
        let mut dev3: *mut c_void = null_mut();
        let qvt = *(dev as *const *const usize);
        let qi: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*qvt);
        let hr = qi(dev, &IID_DEVICE3, &mut dev3);
        println!("QI Device3 hr={hr:#x}");
        let d3vt = *(dev3 as *const *const usize);
        let open_map: unsafe extern "system" fn(*mut c_void, *mut c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*d3vt.add(49));
        let mut heap = null_mut();
        let hr = open_map(dev3, sec, &IID_HEAPOBJ, &mut heap);
        println!("heap-from-mapping hr={hr:#x} heap={heap:p}");
        if heap.is_null() { return; }
        {
            let hvt = *(heap as *const *const usize);
            let get_desc: unsafe extern "system" fn(*mut c_void, *mut u8) =
                core::mem::transmute(*hvt.add(8));
            let mut hw = [0u64; 6];
            get_desc(heap, hw.as_mut_ptr() as *mut u8);
            println!("heap desc size={:#x} align={:#x} flags={:#x} words={hw:x?}", hw[0], hw[4], hw[5] as u32);
        }
        // CPU view of the first 8 MiB (backing we will remap underneath later)
        let va = MapViewOfFileEx(sec, 0xF001F, 0, 0, 8 << 20, null_mut());
        println!("cpu view={va:p}");
        // Placed BUFFER at aligned offset 0, then a 4 KiB-misaligned second one.
        let buf = ResDesc { dimension: 1, alignment: 0, width: 65536, height: 1, depth_or_array: 1, mip_levels: 1, format: 0, sample_count: 1, sample_quality: 0, layout: 0, flags: 0 };
        let place: unsafe extern "system" fn(*mut c_void, *mut c_void, u64, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 29));
        let mut res = null_mut();
        let hr = place(dev, heap, 0, &buf, 0, null_mut(), &IID_RESOURCE, &mut res);
        println!("placed buffer@0 hr={hr:#x} res={res:p} reason={:#x}", reason(dev));
        let mut res2 = null_mut();
        let hr2 = place(dev, heap, 4096, &buf, 0, null_mut(), &IID_RESOURCE, &mut res2);
        println!("placed buffer@4096 hr={hr2:#x} res={res2:p} reason={:#x}", reason(dev));
        // layout variants + texture variant
        for (tag, mut d, off) in [
            ("buf-layout1", ResDesc { dimension: 1, alignment: 0, width: 65536, height: 1, depth_or_array: 1, mip_levels: 1, format: 0, sample_count: 1, sample_quality: 0, layout: 1, flags: 0 }, 0u64),
            ("buf-layout3", ResDesc { dimension: 1, alignment: 0, width: 65536, height: 1, depth_or_array: 1, mip_levels: 1, format: 0, sample_count: 1, sample_quality: 0, layout: 3, flags: 0 }, 65536u64),
            ("tex28-layout0", ResDesc { dimension: 3, alignment: 0, width: 256, height: 256, depth_or_array: 1, mip_levels: 1, format: 28, sample_count: 1, sample_quality: 0, layout: 0, flags: 1 }, 131072u64),
            ("tex28-layout3", ResDesc { dimension: 3, alignment: 0, width: 256, height: 256, depth_or_array: 1, mip_levels: 1, format: 28, sample_count: 1, sample_quality: 0, layout: 3, flags: 1 }, 262144u64),
            ("tex28-layout3-uav", ResDesc { dimension: 3, alignment: 0, width: 256, height: 256, depth_or_array: 1, mip_levels: 1, format: 28, sample_count: 1, sample_quality: 0, layout: 3, flags: 5 }, 393216u64),
        ] {
            let mut r = null_mut();
            let h = place(dev, heap, off, &d, 0, null_mut(), &IID_RESOURCE, &mut r);
            println!("placed {tag}@{off:#x} hr={h:#x} res={r:p} reason={:#x}", reason(dev));
            if !r.is_null() { release(r); }
            d.layout = d.layout; // silence mut warnings
        }
        if res.is_null() && res2.is_null() { return; }
        if res.is_null() { res = res2; res2 = null_mut(); }
        // SRV on it
        let (sheap, start, _inc) = make_heap(dev, 0, 8);
        let srv: ViewFn = core::mem::transmute(vt(dev, 18));
        let vd: [u32; 9] = [42, 1, 0x1688, 0, 0, 0, 1024, 0, 0];
        srv(dev, res, vd.as_ptr(), start);
        println!("srv buffer reason={:#x}", reason(dev));
        poll6(dev, "defer-after-srv");
        // Fence + queue signal (GPU timeline touch)
        let create_fence: unsafe extern "system" fn(*mut c_void, u64, u32, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 36));
        let mut fence = null_mut();
        let hr = create_fence(dev, 0, 0, &IID_FENCE, &mut fence);
        println!("fence hr={hr:#x}");
        #[repr(C)] struct QDesc { ty: u32, prio: i32, flags: u32, node: u32 }
        let qd = QDesc { ty: 0, prio: 0, flags: 0, node: 0 };
        let create_q: unsafe extern "system" fn(*mut c_void, *const QDesc, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 8));
        let mut q = null_mut();
        let hr = create_q(dev, &qd, &IID_QUEUE, &mut q);
        println!("queue hr={hr:#x}");
        if !q.is_null() && !fence.is_null() {
            let qvt2 = *(q as *const *const usize);
            let signal: unsafe extern "system" fn(*mut c_void, *mut c_void, u64) -> i32 =
                core::mem::transmute(*qvt2.add(14));
            let hr = signal(q, fence, 1);
            println!("signal1 hr={hr:#x} reason={:#x}", reason(dev));
        }
        poll6(dev, "defer-after-signal");
        // Remap underneath: unmap CPU view, map a DIFFERENT section at same-ish VA (fresh view)
        if !va.is_null() {
            let ok = UnmapViewOfFileEx(va, 0);
            println!("unmap cpu view ok={ok}");
            let sec2 = CreateFileMappingW(-1isize as *mut c_void, null_mut(), 0x04, 0, 8 << 20, null_mut());
            let va2 = MapViewOfFileEx(sec2, 0xF001F, 0, 0, 8 << 20, null_mut());
            println!("remapped view={va2:p} (was {va:p})");
            if !va2.is_null() { UnmapViewOfFileEx(va2, 0); }
            CloseHandle(sec2);
        }
        poll6(dev, "defer-after-remap");
        release(res); release(res2); release(heap); release(dev3); release(sheap);
        if !va.is_null() { /* already unmapped above */ }
        CloseHandle(sec);
    }
}

fn defer2(dev: *mut c_void) {
    extern "system" {
        fn CreateFileMappingW(f: *mut c_void, a: *const c_void, p: u32, hi: u32, lo: u32, n: *const u16) -> *mut c_void;
        fn MapViewOfFileEx(sec: *mut c_void, access: u32, off_hi: u32, off_lo: u32, size: usize, base: *mut c_void) -> *mut c_void;
        fn UnmapViewOfFileEx(addr: *const c_void, flags: u32) -> i32;
        fn CloseHandle(h: *mut c_void) -> i32;
    }
    unsafe {
        let sec = CreateFileMappingW(-1isize as *mut c_void, null_mut(), 0x0800_0004, 0, 8 << 20, null_mut());
        let va = MapViewOfFileEx(sec, 0xF001F, 0, 0, 8 << 20, null_mut());
        println!("sec={sec:p} va={va:p}");
        let mut dev3: *mut c_void = null_mut();
        let qvt = *(dev as *const *const usize);
        let qi: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*qvt);
        let hr = qi(dev, &IID_DEVICE3, &mut dev3);
        println!("QI Device3 hr={hr:#x}");
        let d3vt = *(dev3 as *const *const usize);
        // variant A: heap from ADDRESS (in-game address-heap path)
        let open_addr: unsafe extern "system" fn(*mut c_void, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*d3vt.add(48));
        let mut heap = null_mut();
        let hr = open_addr(dev3, va, &IID_HEAPOBJ, &mut heap);
        println!("heap-from-address hr={hr:#x} heap={heap:p}");
        // variant B: heap from mapping AFTER cpu view exists
        let open_map: unsafe extern "system" fn(*mut c_void, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*d3vt.add(49));
        let mut heap2 = null_mut();
        let hr2 = open_map(dev3, sec, &IID_HEAPOBJ, &mut heap2);
        println!("heap-from-mapping(after view) hr={hr2:#x} heap={heap2:p}");
        let buf = ResDesc { dimension: 1, alignment: 0, width: 65536, height: 1, depth_or_array: 1, mip_levels: 1, format: 0, sample_count: 1, sample_quality: 0, layout: 1, flags: 0 };
        let place: unsafe extern "system" fn(*mut c_void, *mut c_void, u64, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 29));
        for (tag, h) in [("addr-heap", heap), ("map-heap", heap2)] {
            if h.is_null() { continue; }
            let mut r = null_mut();
            let hr = place(dev, h, 0, &buf, 0, null_mut(), &IID_RESOURCE, &mut r);
            println!("placed buffer@0 on {tag} hr={hr:#x} res={r:p} reason={:#x}", reason(dev));
            if !r.is_null() { release(r); }
        }
        // variant C: placed on a normal DEFAULT heap (standard usage)
        {
            #[repr(C)]
            struct HeapDescPc { size: u64, props: [u32; 5], alignment: u64, flags: u32 }
            let hd = HeapDescPc { size: 8 << 20, props: [1, 0, 0, 1, 1], alignment: 0, flags: 0 };
            let create_heap: unsafe extern "system" fn(*mut c_void, *const HeapDescPc, *const Guid, *mut *mut c_void) -> i32 =
                core::mem::transmute(vt(dev, 28));
            let mut dh = null_mut();
            let hr = create_heap(dev, &hd, &IID_HEAPOBJ, &mut dh);
            println!("create default heap hr={hr:#x} heap={dh:p}");
            if !dh.is_null() {
                let mut r = null_mut();
                let hr = place(dev, dh, 0, &buf, 0, null_mut(), &IID_RESOURCE, &mut r);
                println!("placed buffer@0 on DEFAULT heap hr={hr:#x} res={r:p} reason={:#x}", reason(dev));
                if !r.is_null() { release(r); }
                release(dh);
            }
        }
        // committed control with same desc
        {
            #[repr(C)]
            struct HeapPropsPc { ty: u32, dimension: u32, min_lod: u32, creation_node: u32, visible_node: u32 }
            let hp = HeapPropsPc { ty: 1, dimension: 0, min_lod: 0, creation_node: 1, visible_node: 1 };
            let create_committed: unsafe extern "system" fn(*mut c_void, *const HeapPropsPc, u32, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
                core::mem::transmute(vt(dev, 27));
            let mut r = null_mut();
            let hr = create_committed(dev, &hp, 0, &buf, 0, null_mut(), &IID_RESOURCE, &mut r);
            println!("committed buffer hr={hr:#x} res={r:p} reason={:#x}", reason(dev));
            if !r.is_null() { release(r); }
        }
        if !va.is_null() { UnmapViewOfFileEx(va, 0); }
        CloseHandle(sec);
    }
}

fn defer3(dev: *mut c_void) {
    #[repr(C)]
    struct HeapPropsPc { ty: u32, dimension: u32, min_lod: u32, creation_node: u32, visible_node: u32 }
    #[repr(C)]
    struct HeapDescPc { size: u64, props: [u32; 5], alignment: u64, flags: u32 }
    unsafe {
        let hp = HeapPropsPc { ty: 1, dimension: 0, min_lod: 0, creation_node: 1, visible_node: 1 };
        let create_committed: unsafe extern "system" fn(*mut c_void, *const HeapPropsPc, u32, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 27));
        let place: unsafe extern "system" fn(*mut c_void, *mut c_void, u64, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 29));
        let hd = HeapDescPc { size: 64 << 20, props: [1, 0, 0, 1, 1], alignment: 0, flags: 0 };
        let create_heap: unsafe extern "system" fn(*mut c_void, *const HeapDescPc, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 28));
        let mut dh = null_mut();
        let hr = create_heap(dev, &hd, &IID_HEAPOBJ, &mut dh);
        println!("default heap hr={hr:#x} {dh:p}");
        if dh.is_null() { return; }
        // (fmt, flags, layout, samples) classes from the in-game burst + debug-layer flagged combos
        let classes: [(u32, u32, u32, u32); 24] = [
            (28, 1, 0, 1), (28, 1, 3, 1), (28, 5, 0, 1), (28, 5, 3, 1),
            (39, 2, 0, 1), (39, 2, 3, 1), (39, 3, 0, 1), (39, 3, 3, 1),
            (87, 1, 0, 1), (87, 5, 3, 1), (24, 1, 0, 1), (26, 5, 0, 1),
            (10, 1, 0, 1), (42, 4, 0, 1), (61, 1, 0, 1), (54, 5, 0, 1),
            (41, 4, 0, 1), (19, 2, 0, 1), (53, 2, 0, 1), (28, 1, 3, 4),
            (28, 1, 0, 4), (115, 1, 0, 1), (62, 1, 0, 1), (2, 5, 0, 1),
        ];
        let mut keep: Vec<*mut c_void> = Vec::new();
        let mut off: u64 = 0;
        for (i, (fmt, flags, layout, samples)) in classes.iter().enumerate() {
            let d = ResDesc { dimension: 3, alignment: 0, width: 256, height: 256, depth_or_array: 1, mip_levels: 1, format: *fmt, sample_count: *samples, sample_quality: 0, layout: *layout, flags: *flags };
            let mut r = null_mut();
            let hr = create_committed(dev, &hp, 0, &d, 0, null_mut(), &IID_RESOURCE, &mut r);
            println!("class{i} committed fmt={fmt} flags={flags} layout={layout} samples={samples} hr={hr:#x} reason={:#x}", reason(dev));
            if !r.is_null() { keep.push(r); }
            let mut r2 = null_mut();
            let hr2 = place(dev, dh, off, &d, 0, null_mut(), &IID_RESOURCE, &mut r2);
            println!("class{i} placed@{off:#x} hr={hr2:#x} reason={:#x}", reason(dev));
            if !r2.is_null() { keep.push(r2); }
            off += 4 << 20;
            if reason(dev) != 0 { println!("REMOVED after class{i}"); return; }
        }
        println!("all classes created, polling 120s...");
        for s in 0..1200 {
            let r = reason(dev);
            if r != 0 { println!("REMOVED at +{}ms reason={r:#010x}", s * 100); return; }
            Sleep(100);
        }
        println!("no removal in 120s; releasing {}", keep.len());
        for r in keep { release(r); }
        release(dh);
        poll6(dev, "defer3-after-release");
    }
}

fn defer4(dev: *mut c_void) {
    extern "system" {
        fn VirtualAlloc(addr: *mut c_void, size: usize, ty: u32, prot: u32) -> *mut c_void;
        fn VirtualFree(addr: *mut c_void, size: usize, ty: u32) -> i32;
    }
    unsafe {
        let va = VirtualAlloc(null_mut(), 8 << 20, 0x3000, 0x04);
        println!("va={va:p}");
        if va.is_null() { return; }
        let mut dev3: *mut c_void = null_mut();
        let qvt = *(dev as *const *const usize);
        let qi: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*qvt);
        let hr = qi(dev, &IID_DEVICE3, &mut dev3);
        println!("QI Device3 hr={hr:#x}");
        let d3vt = *(dev3 as *const *const usize);
        let open_addr: unsafe extern "system" fn(*mut c_void, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*d3vt.add(48));
        let mut heap = null_mut();
        let hr = open_addr(dev3, va, &IID_HEAPOBJ, &mut heap);
        println!("heap-from-address(VirtualAlloc) hr={hr:#x} heap={heap:p}");
        if heap.is_null() { return; }
        {
            let hvt = *(heap as *const *const usize);
            let get_desc: unsafe extern "system" fn(*mut c_void, *mut u8) =
                core::mem::transmute(*hvt.add(8));
            let mut hw = [0u64; 6];
            get_desc(heap, hw.as_mut_ptr() as *mut u8);
            println!("heap desc size={:#x} align={:#x} flags={:#x}", hw[0], hw[4], hw[5] as u32);
        }
        let place: unsafe extern "system" fn(*mut c_void, *mut c_void, u64, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 29));
        let mut keep: Vec<*mut c_void> = Vec::new();
        let mut off: u64 = 0;
        for (tag, d) in [
            ("buf-l1", ResDesc { dimension: 1, alignment: 0, width: 65536, height: 1, depth_or_array: 1, mip_levels: 1, format: 0, sample_count: 1, sample_quality: 0, layout: 1, flags: 4 }),
            ("tex28-l0-rt", ResDesc { dimension: 3, alignment: 0, width: 256, height: 256, depth_or_array: 1, mip_levels: 1, format: 28, sample_count: 1, sample_quality: 0, layout: 0, flags: 1 }),
            ("tex28-l1-rt", ResDesc { dimension: 3, alignment: 0, width: 256, height: 256, depth_or_array: 1, mip_levels: 1, format: 28, sample_count: 1, sample_quality: 0, layout: 1, flags: 1 }),
            ("tex28-l3-rt", ResDesc { dimension: 3, alignment: 0, width: 256, height: 256, depth_or_array: 1, mip_levels: 1, format: 28, sample_count: 1, sample_quality: 0, layout: 3, flags: 1 }),
            ("tex39-l3-ds", ResDesc { dimension: 3, alignment: 0, width: 256, height: 256, depth_or_array: 1, mip_levels: 1, format: 39, sample_count: 1, sample_quality: 0, layout: 3, flags: 2 }),
            ("tex28-l3-rt4x", ResDesc { dimension: 3, alignment: 0, width: 256, height: 256, depth_or_array: 1, mip_levels: 1, format: 28, sample_count: 4, sample_quality: 0, layout: 3, flags: 1 }),
        ] {
            let mut r = null_mut();
            let hr = place(dev, heap, off, &d, 0, null_mut(), &IID_RESOURCE, &mut r);
            println!("placed {tag}@{off:#x} hr={hr:#x} res={r:p} reason={:#x}", reason(dev));
            if !r.is_null() { keep.push(r); }
            off += 1 << 20;
        }
        println!("polling 120s...");
        for s in 0..1200 {
            let r = reason(dev);
            if r != 0 { println!("REMOVED at +{}ms reason={r:#010x}", s * 100); return; }
            Sleep(100);
        }
        println!("no removal in 120s");
        for r in keep { release(r); }
        release(heap);
        VirtualFree(va, 0, 0x8000);
    }
}

fn defer5_cell(dev: *mut c_void, tag: &str, prot: u32) {
    extern "system" {
        fn CreateFileMappingW(f: *mut c_void, a: *const c_void, p: u32, hi: u32, lo: u32, n: *const u16) -> *mut c_void;
        fn MapViewOfFileEx(sec: *mut c_void, access: u32, off_hi: u32, off_lo: u32, size: usize, base: *mut c_void) -> *mut c_void;
        fn UnmapViewOfFileEx(addr: *const c_void, flags: u32) -> i32;
        fn VirtualAlloc(addr: *mut c_void, size: usize, ty: u32, pr: u32) -> *mut c_void;
        fn CloseHandle(h: *mut c_void) -> i32;
    }
    unsafe {
        let sec = CreateFileMappingW(-1isize as *mut c_void, null_mut(), prot, 0, 16 << 20, null_mut());
        println!("[{tag}] sec={sec:p} prot={prot:#x}");
        if sec.is_null() || sec as isize == -1 { return; }
        let va = MapViewOfFileEx(sec, 0xF001F, 0, 0, 16 << 20, null_mut());
        println!("[{tag}] cpu view={va:p}");
        if va.is_null() { CloseHandle(sec); return; }
        if prot & 0x0400_0000 != 0 {
            // SEC_RESERVE: commit per-view via VirtualAlloc MEM_COMMIT on the view
            let c = VirtualAlloc(va, 16 << 20, 0x1000, 0x04);
            println!("[{tag}] view commit={c:p}");
        } else {
            // touch every page (demand-zero fault-in)
            let p = va as *mut u8;
            let mut i = 0usize;
            while i < (16 << 20) { std::ptr::write_volatile(p.add(i), 0xAB); i += 4096; }
            println!("[{tag}] touched all pages");
        }
        let mut dev3: *mut c_void = null_mut();
        let qvt = *(dev as *const *const usize);
        let qi: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*qvt);
        let hr = qi(dev, &IID_DEVICE3, &mut dev3);
        let d3vt = *(dev3 as *const *const usize);
        let open_map: unsafe extern "system" fn(*mut c_void, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*d3vt.add(49));
        let mut heap = null_mut();
        let hr = open_map(dev3, sec, &IID_HEAPOBJ, &mut heap);
        println!("[{tag}] heap-from-mapping hr={hr:#x} heap={heap:p}");
        if heap.is_null() { UnmapViewOfFileEx(va, 0); CloseHandle(sec); return; }
        let place: unsafe extern "system" fn(*mut c_void, *mut c_void, u64, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 29));
        let mut keep: Vec<*mut c_void> = Vec::new();
        let mut off: u64 = 0;
        for (t2, d) in [
            ("buf-l1-ca", ResDesc { dimension: 1, alignment: 0, width: 65536, height: 1, depth_or_array: 1, mip_levels: 1, format: 0, sample_count: 1, sample_quality: 0, layout: 1, flags: 0x14 }),
            ("buf-l1", ResDesc { dimension: 1, alignment: 0, width: 65536, height: 1, depth_or_array: 1, mip_levels: 1, format: 0, sample_count: 1, sample_quality: 0, layout: 1, flags: 4 }),
            ("tex28-l1-rt-ca", ResDesc { dimension: 3, alignment: 0, width: 256, height: 256, depth_or_array: 1, mip_levels: 1, format: 28, sample_count: 1, sample_quality: 0, layout: 1, flags: 0x11 }),
            ("tex28-l0-rt-ca", ResDesc { dimension: 3, alignment: 0, width: 256, height: 256, depth_or_array: 1, mip_levels: 1, format: 28, sample_count: 1, sample_quality: 0, layout: 0, flags: 0x11 }),
            ("tex28-l3-rt-ca", ResDesc { dimension: 3, alignment: 0, width: 256, height: 256, depth_or_array: 1, mip_levels: 1, format: 28, sample_count: 1, sample_quality: 0, layout: 3, flags: 0x11 }),
            ("tex28-l0-uav-ca", ResDesc { dimension: 3, alignment: 0, width: 256, height: 256, depth_or_array: 1, mip_levels: 1, format: 28, sample_count: 1, sample_quality: 0, layout: 0, flags: 0x15 }),
        ] {
            let mut r = null_mut();
            let hr = place(dev, heap, off, &d, 0, null_mut(), &IID_RESOURCE, &mut r);
            println!("[{tag}] placed {t2}@{off:#x} hr={hr:#x} reason={:#x}", reason(dev));
            if !r.is_null() { keep.push(r); }
            off += 1 << 20;
            if reason(dev) != 0 { println!("[{tag}] REMOVED after {t2}"); return; }
        }
        // scatter churn: unmap cpu view, remap same section at different offset, write, unmap
        UnmapViewOfFileEx(va, 0);
        let va2 = MapViewOfFileEx(sec, 0xF001F, 0, 1 << 20, 4 << 20, null_mut());
        println!("[{tag}] churn remap va2={va2:p} reason={:#x}", reason(dev));
        if !va2.is_null() {
            let p = va2 as *mut u8;
            let mut i = 0usize;
            while i < (4 << 20) { std::ptr::write_volatile(p.add(i), 0xCD); i += 4096; }
            UnmapViewOfFileEx(va2, 0);
        }
        println!("[{tag}] polling 120s ({} resources kept)...", keep.len());
        for s in 0..1200 {
            let r = reason(dev);
            if r != 0 { println!("[{tag}] REMOVED at +{}ms reason={r:#010x}", s * 100); return; }
            Sleep(100);
        }
        println!("[{tag}] no removal in 120s");
        for r in keep { release(r); }
        release(heap);
        CloseHandle(sec);
    }
}

fn defer5(dev: *mut c_void) {
    println!("=== cell SEC_COMMIT ===");
    defer5_cell(dev, "seccommit", 0x0800_0004);
    if reason(dev) != 0 { println!("device removed after seccommit cell"); return; }
    println!("=== cell SEC_RESERVE ===");
    defer5_cell(dev, "secreserve", 0x0400_0004);
}

fn defer6(dev: *mut c_void) {
    extern "system" {
        fn VirtualAlloc(addr: *mut c_void, size: usize, ty: u32, pr: u32) -> *mut c_void;
        fn VirtualFree(addr: *mut c_void, size: usize, ty: u32) -> i32;
    }
    unsafe {
        // 256 MiB committed region, touched (mirrors in-game address heap over title pool)
        let va = VirtualAlloc(null_mut(), 256 << 20, 0x3000, 0x04);
        println!("va={va:p}");
        if va.is_null() { return; }
        let p = va as *mut u8;
        let mut i = 0usize;
        while i < (256 << 20) { std::ptr::write_volatile(p.add(i), 0xAB); i += 4096; }
        println!("touched 256MiB");
        let mut dev3: *mut c_void = null_mut();
        let qvt = *(dev as *const *const usize);
        let qi: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*qvt);
        let _ = qi(dev, &IID_DEVICE3, &mut dev3);
        let d3vt = *(dev3 as *const *const usize);
        let open_addr: unsafe extern "system" fn(*mut c_void, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*d3vt.add(48));
        let mut heap = null_mut();
        let hr = open_addr(dev3, va, &IID_HEAPOBJ, &mut heap);
        println!("heap-from-address hr={hr:#x} heap={heap:p}");
        if heap.is_null() { return; }
        let place: unsafe extern "system" fn(*mut c_void, *mut c_void, u64, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 29));
        let mut keep: Vec<*mut c_void> = Vec::new();
        let mut fails = 0u32;
        // 3000 buffers of 64 KiB at 64 KiB-aligned offsets, alternating flags like in-game
        for n in 0..3000u64 {
            let flags = [0x14u32, 4 | 0x10, 0x10, 0x14 | 4][(n % 4) as usize];
            let d = ResDesc { dimension: 1, alignment: 0, width: 65536, height: 1, depth_or_array: 1, mip_levels: 1, format: 0, sample_count: 1, sample_quality: 0, layout: 1, flags };
            let mut r = null_mut();
            let hr = place(dev, heap, n * 65536, &d, 0, null_mut(), &IID_RESOURCE, &mut r);
            if hr < 0 || r.is_null() {
                fails += 1;
                if fails <= 3 { println!("n={n} hr={hr:#x} flags={flags:#x} reason={:#x}", reason(dev)); }
            } else { keep.push(r); }
            if n % 500 == 499 {
                println!("n={} ok={} fails={} reason={:#x}", n + 1, keep.len(), fails, reason(dev));
                if reason(dev) != 0 { println!("REMOVED during creates at n={}", n + 1); return; }
            }
        }
        println!("created ok={} fails={} polling 180s...", keep.len(), fails);
        for s in 0..1800 {
            let r = reason(dev);
            if r != 0 { println!("REMOVED at +{}ms reason={r:#010x}", s * 100); return; }
            Sleep(100);
        }
        println!("no removal in 180s");
        for r in keep { release(r); }
        release(heap);
        VirtualFree(va, 0, 0x8000);
    }
}

fn defer7(dev: *mut c_void) {
    extern "system" {
        fn VirtualAlloc(addr: *mut c_void, size: usize, ty: u32, pr: u32) -> *mut c_void;
        fn VirtualFree(addr: *mut c_void, size: usize, ty: u32) -> i32;
        fn GetLastError() -> u32;
        fn UnmapViewOfFileEx(addr: *const c_void, flags: u32) -> i32;
    }
    unsafe {
        let va = VirtualAlloc(null_mut(), 64 << 20, 0x3000, 0x04) as *mut u8;
        println!("va={va:p}");
        if va.is_null() { return; }
        let mut i = 0usize;
        while i < (64 << 20) { std::ptr::write_volatile(va.add(i), 0xAB); i += 4096; }
        let mut dev3: *mut c_void = null_mut();
        let qvt = *(dev as *const *const usize);
        let qi: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*qvt);
        let _ = qi(dev, &IID_DEVICE3, &mut dev3);
        let d3vt = *(dev3 as *const *const usize);
        let open_addr: unsafe extern "system" fn(*mut c_void, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*d3vt.add(48));
        let mut heap = null_mut();
        let hr = open_addr(dev3, va as *const c_void, &IID_HEAPOBJ, &mut heap);
        println!("heap-from-address hr={hr:#x} heap={heap:p}");
        if heap.is_null() { return; }
        let place: unsafe extern "system" fn(*mut c_void, *mut c_void, u64, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 29));
        let mut keep: Vec<*mut c_void> = Vec::new();
        for n in 0..64u64 {
            let d = ResDesc { dimension: 1, alignment: 0, width: 65536, height: 1, depth_or_array: 1, mip_levels: 1, format: 0, sample_count: 1, sample_quality: 0, layout: 1, flags: 0x14 };
            let mut r = null_mut();
            let hr = place(dev, heap, n * 65536, &d, 0, null_mut(), &IID_RESOURCE, &mut r);
            if !r.is_null() { keep.push(r); } else { println!("n={n} hr={hr:#x}"); }
        }
        println!("placed {} buffers, reason={:#x}", keep.len(), reason(dev));
        // scatter-style interference INSIDE the live address-heap VA range:
        // 1) VirtualFree one page in the middle (private-page release analog)
        let victim = va.add(32 << 20);
        let ok = VirtualFree(victim as *mut c_void, 4096, 0x8000);
        println!("VirtualFree(page@32MiB) ok={ok} gle={} reason={:#x}", GetLastError(), reason(dev));
        poll6(dev, "defer7-after-vfree");
        // 2) decommit a range via VirtualFree MEM_DECOMMIT
        let ok2 = VirtualFree(va.add(16 << 20) as *mut c_void, 65536, 0x4000);
        println!("VirtualFree(MEM_DECOMMIT 64K@16MiB) ok={ok2} gle={} reason={:#x}", GetLastError(), reason(dev));
        poll6(dev, "defer7-after-decommit");
        // 3) re-commit and write again
        let c = VirtualAlloc(va.add(32 << 20) as *mut c_void, 4096, 0x1000, 0x04);
        println!("recommit={c:p} reason={:#x}", reason(dev));
        if !c.is_null() { std::ptr::write_volatile(va.add(32 << 20), 0x77); }
        for s in 0..600 {
            let r = reason(dev);
            if r != 0 { println!("REMOVED at +{}ms reason={r:#010x}", s * 100); return; }
            Sleep(100);
        }
        println!("no removal in 60s");
        for r in keep { release(r); }
        release(heap);
    }
}

fn defer8(dev: *mut c_void) {
    #[link(name = "psapi")]
    extern "system" {
        fn CreateFileMappingW(f: *mut c_void, a: *const c_void, p: u32, hi: u32, lo: u32, n: *const u16) -> *mut c_void;
        fn MapViewOfFileEx(sec: *mut c_void, access: u32, off_hi: u32, off_lo: u32, size: usize, base: *mut c_void) -> *mut c_void;
        fn UnmapViewOfFileEx(addr: *const c_void, flags: u32) -> i32;
        fn CloseHandle(h: *mut c_void) -> i32;
        fn GetPerformanceInfo(out: *mut u8, size: u32) -> i32;
    }
    unsafe {
        let free_commit = |tag: &str| {
            let mut buf = [0u8; 112];
            if GetPerformanceInfo(buf.as_mut_ptr(), 112) != 0 {
                let rd = |o: usize| u64::from_le_bytes([buf[o], buf[o+1], buf[o+2], buf[o+3], buf[o+4], buf[o+5], buf[o+6], buf[o+7]]);
                let commit_total = rd(8);
                let commit_limit = rd(16);
                let page_size = rd(96);
                println!("[{tag}] commit_free_gb={:.2}", (commit_limit - commit_total) as f64 * page_size as f64 / 1e9);
            }
        };
        let mut dev3: *mut c_void = null_mut();
        let qvt = *(dev as *const *const usize);
        let qi: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*qvt);
        let _ = qi(dev, &IID_DEVICE3, &mut dev3);
        let d3vt = *(dev3 as *const *const usize);
        let open_map: unsafe extern "system" fn(*mut c_void, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*d3vt.add(49));
        let place: unsafe extern "system" fn(*mut c_void, *mut c_void, u64, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 29));
        free_commit("start");
        let mut all_keep: Vec<*mut c_void> = Vec::new();
        let mut all_heaps: Vec<*mut c_void> = Vec::new();
        for s in 0..24u64 {
            let sec = CreateFileMappingW(-1isize as *mut c_void, null_mut(), 0x0800_0004, 0, 256 << 20, null_mut());
            if sec.is_null() || sec as isize == -1 { println!("sec{s} create failed"); break; }
            let va = MapViewOfFileEx(sec, 0xF001F, 0, 0, 256 << 20, null_mut());
            if va.is_null() { println!("sec{s} map failed"); break; }
            let p = va as *mut u8;
            let mut i = 0usize;
            while i < (256 << 20) { std::ptr::write_volatile(p.add(i), 0xAB); i += 4096; }
            let mut heap = null_mut();
            let hr = open_map(dev3, sec, &IID_HEAPOBJ, &mut heap);
            if heap.is_null() { println!("sec{s} heap open hr={hr:#x}"); UnmapViewOfFileEx(va, 0); CloseHandle(sec); continue; }
            all_heaps.push(heap);
            let mut ok = 0;
            for n in 0..200u64 {
                let d = ResDesc { dimension: 1, alignment: 0, width: 65536, height: 1, depth_or_array: 1, mip_levels: 1, format: 0, sample_count: 1, sample_quality: 0, layout: 1, flags: 0x14 };
                let mut r = null_mut();
                let hr = place(dev, heap, n * 65536, &d, 0, null_mut(), &IID_RESOURCE, &mut r);
                if !r.is_null() { all_keep.push(r); ok += 1; }
                else if n < 2 { println!("sec{s} n={n} place hr={hr:#x}"); }
            }
            UnmapViewOfFileEx(va, 0);
            CloseHandle(sec);
            free_commit(&format!("sec{s} ok={ok}"));
            let r = reason(dev);
            if r != 0 { println!("REMOVED after sec{s} reason={r:#010x}"); return; }
        }
        println!("polling 180s after {} sections, {} buffers...", all_heaps.len(), all_keep.len());
        for t in 0..1800 {
            let r = reason(dev);
            if r != 0 { println!("REMOVED at +{}ms reason={r:#010x}", t * 100); return; }
            Sleep(100);
        }
        free_commit("end");
        println!("no removal in 180s");
    }
}

fn warp_probe() {
    extern "system" {
        fn LoadLibraryExW(n: *const u16, f: *mut c_void, flags: u32) -> *mut c_void;
        fn GetProcAddress(m: *mut c_void, n: *const u8) -> *const c_void;
        fn CreateFileMappingW(f: *mut c_void, a: *const c_void, p: u32, hi: u32, lo: u32, n: *const u16) -> *mut c_void;
        fn MapViewOfFileEx(sec: *mut c_void, access: u32, off_hi: u32, off_lo: u32, size: usize, base: *mut c_void) -> *mut c_void;
        fn UnmapViewOfFileEx(addr: *const c_void, flags: u32) -> i32;
        fn CloseHandle(h: *mut c_void) -> i32;
        fn Sleep(ms: u32);
    }
    unsafe {
        let dx = LoadLibraryExW("dxgi.dll\0".encode_utf16().collect::<Vec<u16>>().as_ptr(), null_mut(), 0x800);
        let mk: unsafe extern "system" fn(*const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(GetProcAddress(dx, b"CreateDXGIFactory1\0".as_ptr()));
        const IID_FAC1: Guid = Guid { d1: 0x7b71_66ec, d2: 0x21c7, d3: 0x44ae, d4: [0xb2, 0x1a, 0xc9, 0xae, 0x32, 0x1a, 0xe3, 0x69] };
        const IID_ADP: Guid = Guid { d1: 0x2411_e7e1, d2: 0x12ac, d3: 0x4ccf, d4: [0xbd, 0x14, 0x97, 0x98, 0xe8, 0x53, 0x4d, 0xc0] };
        let mut fac: *mut c_void = null_mut();
        let hr = mk(&IID_FAC1, &mut fac);
        println!("factory1 hr={hr:#x} fac={fac:p}");
        if fac.is_null() { return; }
        let fvt = *(fac as *const *const usize);
        let enum_adapters: unsafe extern "system" fn(*mut c_void, u32, *mut *mut c_void) -> i32 =
            core::mem::transmute(*fvt.add(7));
        let mut warp_ad: *mut c_void = null_mut();
        for i in 0..8u32 {
            let mut ad: *mut c_void = null_mut();
            let hr = enum_adapters(fac, i, &mut ad);
            if hr < 0 || ad.is_null() { println!("adapter{i} end hr={hr:#x}"); break; }
            let avt = *(ad as *const *const usize);
            let get_desc: unsafe extern "system" fn(*mut c_void, *mut u8) = core::mem::transmute(*avt.add(8));
            let mut desc = [0u8; 320];
            get_desc(ad, desc.as_mut_ptr());
            let at = |o: usize| u32::from_le_bytes([desc[o], desc[o+1], desc[o+2], desc[o+3]]);
            println!("adapter{i} flags@296={:#x} @304={:#x} vendor={:#x}", at(296), at(304), at(256));
            if at(256) == 0x1414 {
                warp_ad = ad;
                println!("adapter{i} is SOFTWARE (warp)");
                break;
            }
            let rel: unsafe extern "system" fn(*mut c_void) -> u32 = core::mem::transmute(*avt.add(2));
            rel(ad);
        }
        if warp_ad.is_null() { println!("no warp adapter found"); return; }
        let d12 = LoadLibraryExW("d3d12.dll\0".encode_utf16().collect::<Vec<u16>>().as_ptr(), null_mut(), 0x800);
        let create_dev: unsafe extern "system" fn(*mut c_void, u32, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(GetProcAddress(d12, b"D3D12CreateDevice\0".as_ptr()));
        let mut wdev: *mut c_void = null_mut();
        let hr = create_dev(warp_ad, 0xb000, &IID_DEVICE, &mut wdev);
        println!("warp device hr={hr:#x} dev={wdev:p}");
        if wdev.is_null() { return; }
        // SEC_COMMIT section + touched + file heap + placed buffers/textures + poll (Classy pattern)
        let sec = CreateFileMappingW(-1isize as *mut c_void, null_mut(), 0x0800_0004, 0, 16 << 20, null_mut());
        let va = MapViewOfFileEx(sec, 0xF001F, 0, 0, 16 << 20, null_mut());
        println!("sec={sec:p} va={va:p}");
        let p = va as *mut u8;
        let mut i = 0usize;
        while i < (16 << 20) { std::ptr::write_volatile(p.add(i), 0xAB); i += 4096; }
        let mut dev3: *mut c_void = null_mut();
        let qvt = *(wdev as *const *const usize);
        let qi: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*qvt);
        let hr = qi(wdev, &IID_DEVICE3, &mut dev3);
        println!("warp QI dev3 hr={hr:#x}");
        let d3vt = *(dev3 as *const *const usize);
        let open_map: unsafe extern "system" fn(*mut c_void, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*d3vt.add(49));
        let mut heap = null_mut();
        let hr = open_map(dev3, sec, &IID_HEAPOBJ, &mut heap);
        println!("warp heap-from-mapping hr={hr:#x} heap={heap:p} reason={:#x}", reason(wdev));
        if heap.is_null() { return; }
        let place: unsafe extern "system" fn(*mut c_void, *mut c_void, u64, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(wdev, 29));
        let mut off: u64 = 0;
        for (tag, d) in [
            ("buf-l1-ca", ResDesc { dimension: 1, alignment: 0, width: 65536, height: 1, depth_or_array: 1, mip_levels: 1, format: 0, sample_count: 1, sample_quality: 0, layout: 1, flags: 0x14 }),
            ("tex28-l1-rt-ca", ResDesc { dimension: 3, alignment: 0, width: 256, height: 256, depth_or_array: 1, mip_levels: 1, format: 28, sample_count: 1, sample_quality: 0, layout: 1, flags: 0x11 }),
            ("tex28-l0-rt-ca", ResDesc { dimension: 3, alignment: 0, width: 256, height: 256, depth_or_array: 1, mip_levels: 1, format: 28, sample_count: 1, sample_quality: 0, layout: 0, flags: 0x11 }),
            ("tex28-l3-rt-ca", ResDesc { dimension: 3, alignment: 0, width: 256, height: 256, depth_or_array: 1, mip_levels: 1, format: 28, sample_count: 1, sample_quality: 0, layout: 3, flags: 0x11 }),
        ] {
            let mut r = null_mut();
            let hr = place(wdev, heap, off, &d, 0, null_mut(), &IID_RESOURCE, &mut r);
            println!("warp placed {tag}@{off:#x} hr={hr:#x} reason={:#x}", reason(wdev));
            if !r.is_null() { release(r); }
            off += 1 << 20;
        }
        UnmapViewOfFileEx(va, 0);
        println!("warp polling 60s...");
        for s in 0..600 {
            let r = reason(wdev);
            if r != 0 { println!("WARP REMOVED at +{}ms reason={r:#010x}", s * 100); return; }
            Sleep(100);
        }
        println!("warp no removal in 60s");
    }
}

fn defer9(dev: *mut c_void) {
    extern "system" {
        fn VirtualAlloc(addr: *mut c_void, size: usize, ty: u32, pr: u32) -> *mut c_void;
        fn VirtualFree(addr: *mut c_void, size: usize, ty: u32) -> i32;
        fn CreateFileMappingW(f: *mut c_void, a: *const c_void, p: u32, hi: u32, lo: u32, n: *const u16) -> *mut c_void;
        fn MapViewOfFileEx(sec: *mut c_void, access: u32, off_hi: u32, off_lo: u32, size: usize, base: *mut c_void) -> *mut c_void;
        fn GetModuleHandleA(n: *const u8) -> *mut c_void;
        fn GetProcAddress(m: *mut c_void, n: *const u8) -> *const c_void;
        fn UnmapViewOfFileEx(addr: *const c_void, flags: u32) -> i32;
        fn UnmapViewOfFile(addr: *const c_void) -> i32;
        fn GetCurrentProcess() -> *mut c_void;
        fn CloseHandle(h: *mut c_void) -> i32;
        fn Sleep(ms: u32);
    }
    unsafe {
        let mut dev3: *mut c_void = null_mut();
        let qvt = *(dev as *const *const usize);
        let qi: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*qvt);
        let _ = qi(dev, &IID_DEVICE3, &mut dev3);
        let d3vt = *(dev3 as *const *const usize);
        let open_addr: unsafe extern "system" fn(*mut c_void, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*d3vt.add(48));
        let open_map: unsafe extern "system" fn(*mut c_void, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*d3vt.add(49));
        let place: unsafe extern "system" fn(*mut c_void, *mut c_void, u64, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 29));
        // A: address heap over 64MiB touched region + 500 buffers
        let va = VirtualAlloc(null_mut(), 64 << 20, 0x3000, 0x04) as *mut u8;
        let mut i = 0usize;
        while i < (64 << 20) { std::ptr::write_volatile(va.add(i), 0xAB); i += 4096; }
        let mut aheap = null_mut();
        let hr = open_addr(dev3, va as *const c_void, &IID_HEAPOBJ, &mut aheap);
        println!("addr heap hr={hr:#x} {aheap:p}");
        // B: file heap over 64MiB SEC_COMMIT touched section + 500 buffers
        let sec = CreateFileMappingW(-1isize as *mut c_void, null_mut(), 0x0800_0004, 0, 64 << 20, null_mut());
        let sva = MapViewOfFileEx(sec, 0xF001F, 0, 0, 64 << 20, null_mut()) as *mut u8;
        let mut i = 0usize;
        while i < (64 << 20) { std::ptr::write_volatile(sva.add(i), 0xCD); i += 4096; }
        let mut fheap = null_mut();
        let hr = open_map(dev3, sec, &IID_HEAPOBJ, &mut fheap);
        println!("file heap hr={hr:#x} {fheap:p}");
        let mut keep: Vec<*mut c_void> = Vec::new();
        let buf = ResDesc { dimension: 1, alignment: 0, width: 65536, height: 1, depth_or_array: 1, mip_levels: 1, format: 0, sample_count: 1, sample_quality: 0, layout: 1, flags: 0x14 };
        for n in 0..500u64 {
            let mut r = null_mut();
            place(dev, aheap, n * 65536, &buf, 0, null_mut(), &IID_RESOURCE, &mut r);
            if !r.is_null() { keep.push(r); }
            let mut r2 = null_mut();
            place(dev, fheap, n * 65536, &buf, 0, null_mut(), &IID_RESOURCE, &mut r2);
            if !r2.is_null() { keep.push(r2); }
        }
        println!("placed total={} reason={:#x}", keep.len(), reason(dev));
        // C: placeholder scatter churn on a separate reserved region mapping the same section
        let pool = {
            type Alloc2Fn = unsafe extern "system" fn(*mut c_void, *mut c_void, usize, u32, u32, *mut c_void, u32) -> *mut c_void;
            let kb2 = GetModuleHandleA(b"kernelbase.dll\0".as_ptr());
            let alloc2: Alloc2Fn = core::mem::transmute(GetProcAddress(kb2, b"VirtualAlloc2\0".as_ptr()));
            alloc2(-1isize as *mut c_void, null_mut(), 4 << 20, 0x2000 | 0x0004_0000, 0x01, null_mut(), 0)
        };
        println!("placeholder pool={pool:p}");
        if !pool.is_null() {
            type Map3Fn = unsafe extern "system" fn(*mut c_void, *mut c_void, *mut c_void, u64, usize, u32, u32, *mut c_void, u32) -> *mut c_void;
            let kb = GetModuleHandleA(b"kernelbase.dll\0".as_ptr());
            let map3: Map3Fn = core::mem::transmute(GetProcAddress(kb, b"MapViewOfFile3\0".as_ptr()));
            for round in 0..8u64 {
                let off = round * (512 << 10);
                let v = map3(sec, GetCurrentProcess(), pool.add(off as usize) as *mut c_void, off, 512 << 10, 0x4000, 0x04, null_mut(), 0);
                if v.is_null() { println!("churn map round={round} failed"); break; }
                std::ptr::write_volatile(v as *mut u8, 0x77);
                let ok1 = UnmapViewOfFileEx(v, 0x2);
                let ok2 = VirtualFree(v, 512 << 10, 0x8000 | 0x2);
                println!("churn round={round} unmapEx={ok1} freePreserve={ok2} reason={:#x}", reason(dev));
            }
            VirtualFree(pool, 0, 0x8000);
        }
        // D: fence + queue signals x200 (sequential), no executes
        #[repr(C)] struct QDesc { ty: u32, prio: i32, flags: u32, node: u32 }
        let create_fence: unsafe extern "system" fn(*mut c_void, u64, u32, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 36));
        let mut fence = null_mut();
        create_fence(dev, 0, 0, &IID_FENCE, &mut fence);
        let qd = QDesc { ty: 0, prio: 0, flags: 0, node: 0 };
        let create_q: unsafe extern "system" fn(*mut c_void, *const QDesc, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 8));
        let mut q = null_mut();
        let hr = create_q(dev, &qd, &IID_QUEUE, &mut q);
        println!("queue hr={hr:#x} reason={:#x}", reason(dev));
        if !q.is_null() && !fence.is_null() {
            let qvt2 = *(q as *const *const usize);
            let signal: unsafe extern "system" fn(*mut c_void, *mut c_void, u64) -> i32 =
                core::mem::transmute(*qvt2.add(14));
            for v in 1..200u64 { signal(q, fence, v); }
            println!("signaled 1..200 reason={:#x}", reason(dev));
        }
        // E: checkpoint-style second queue create (sync-point discriminator)
        let mut q2 = null_mut();
        let hr = create_q(dev, &qd, &IID_QUEUE, &mut q2);
        println!("checkpoint queue2 hr={hr:#x} reason={:#x}", reason(dev));
        println!("polling 180s...");
        for s in 0..1800 {
            let r = reason(dev);
            if r != 0 { println!("REMOVED at +{}ms reason={r:#010x}", s * 100); return; }
            Sleep(100);
        }
        println!("no removal in 180s ({} resources)", keep.len());
        for r in keep { release(r); }
        if !fence.is_null() { release(fence); }
        if !q.is_null() { release(q); }
        if !q2.is_null() { release(q2); }
        release(aheap); release(fheap);
        UnmapViewOfFileEx(sva as *const c_void, 0);
        CloseHandle(sec);
        VirtualFree(va as *mut c_void, 0, 0x8000);
    }
}

fn defer10(dev: *mut c_void) {
    #[repr(C)]
    struct HeapPropsPc { ty: u32, dimension: u32, min_lod: u32, creation_node: u32, visible_node: u32 }
    #[repr(C)]
    struct HeapDescPc { size: u64, props: [u32; 5], alignment: u64, flags: u32 }
    unsafe {
        let hp = HeapPropsPc { ty: 1, dimension: 0, min_lod: 0, creation_node: 1, visible_node: 1 };
        let create_committed: unsafe extern "system" fn(*mut c_void, *const HeapPropsPc, u32, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 27));
        let create_heap: unsafe extern "system" fn(*mut c_void, *const HeapDescPc, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 28));
        let mut keep: Vec<*mut c_void> = Vec::new();
        let mut mkres = |d: &ResDesc, keep: &mut Vec<*mut c_void>| -> *mut c_void {
            let mut r = null_mut();
            let hr = create_committed(dev, &hp, 0, d, 0, null_mut(), &IID_RESOURCE, &mut r);
            if hr < 0 || r.is_null() { return null_mut(); }
            keep.push(r);
            r
        };
        // descriptor heaps via probe-proven make_heap (correct slot-9 ABI)
        let (srv_heap, srv_start, srv_inc) = make_heap(dev, 0, 8192);
        let (rtv_heap, rtv_start, rtv_inc) = make_heap(dev, 2, 8192);
        let mut sheaps: Vec<*mut c_void> = vec![srv_heap, rtv_heap];
        // SCALE: 1500 committed textures (256x256 fmt28 RT+UAV) + SRV/RTV on each via CPU handles (bump alloc from 0, inc 32)
        let srv_fn: ViewFn = core::mem::transmute(vt(dev, 18));
        let rtv_fn: ViewFn = core::mem::transmute(vt(dev, 20));
        let tex = ResDesc { dimension: 3, alignment: 0, width: 256, height: 256, depth_or_array: 1, mip_levels: 1, format: 28, sample_count: 1, sample_quality: 0, layout: 0, flags: 5 };
        let mut srv_next: usize = srv_start;
        let mut rtv_next: usize = rtv_start;
        for n in 0..1500u64 {
            let r = mkres(&tex, &mut keep);
            if r.is_null() { println!("tex n={n} create failed reason={:#x}", reason(dev)); break; }
            let rvd: [u32; 4] = [28, 4, 0, 0];
            rtv_fn(dev, r, rvd.as_ptr(), rtv_next);
            rtv_next += rtv_inc;
            if n % 250 == 249 {
                println!("n={} reason={:#x}", n + 1, reason(dev));
                if reason(dev) != 0 { println!("REMOVED at tex n={}", n + 1); return; }
            }
        }
        println!("textures+views done reason={:#x}", reason(dev));
        // depth resources + translated SRV (R32F) like prod gate
        let dtex = ResDesc { dimension: 3, alignment: 0, width: 512, height: 512, depth_or_array: 1, mip_levels: 1, format: 40, sample_count: 1, sample_quality: 0, layout: 0, flags: 2 };
        let dsv_fn: ViewFn = core::mem::transmute(vt(dev, 21));
        for n in 0..200u64 {
            let r = mkres(&dtex, &mut keep);
            if r.is_null() { println!("dtex n={n} failed reason={:#x}", reason(dev)); break; }
            let dvd: [u32; 4] = [40, 3, 0, 0];
            dsv_fn(dev, r, dvd.as_ptr(), rtv_next);
            rtv_next += rtv_inc;
            if n % 50 == 49 && reason(dev) != 0 { println!("REMOVED at dtex n={}", n + 1); return; }
        }
        println!("depth done reason={:#x}; polling 180s...", reason(dev));
        for s in 0..1800 {
            let r = reason(dev);
            if r != 0 { println!("REMOVED at +{}ms reason={r:#010x}", s * 100); return; }
            Sleep(100);
        }
        println!("no removal in 180s; releasing {}", keep.len());
        for r in keep { release(r); }
        for h in sheaps { release(h); }
    }
}

fn defer11(dev: *mut c_void) {
    #[repr(C)]
    struct HeapPropsPc { ty: u32, dimension: u32, min_lod: u32, creation_node: u32, visible_node: u32 }
    unsafe {
        let hp = HeapPropsPc { ty: 1, dimension: 0, min_lod: 0, creation_node: 1, visible_node: 1 };
        let create_committed: unsafe extern "system" fn(*mut c_void, *const HeapPropsPc, u32, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 27));
        let (srv_heap, srv_start, srv_inc) = make_heap(dev, 0, 64);
        let (rtv_heap, rtv_start, rtv_inc) = make_heap(dev, 2, 64);
        let srv_fn: ViewFn = core::mem::transmute(vt(dev, 18));
        let rtv_fn: ViewFn = core::mem::transmute(vt(dev, 20));
        let tex = ResDesc { dimension: 3, alignment: 0, width: 256, height: 256, depth_or_array: 1, mip_levels: 1, format: 28, sample_count: 1, sample_quality: 0, layout: 0, flags: 5 };
        let mut r = null_mut();
        let hr = create_committed(dev, &hp, 0, &tex, 0, null_mut(), &IID_RESOURCE, &mut r);
        println!("tex hr={hr:#x} r={r:p} reason={:#x}", reason(dev));
        if r.is_null() { return; }
        let mode = std::env::args().nth(2).unwrap_or_else(|| "srv".into());
        if mode == "srv" {
            let svd: [u32; 10] = [28, 4, 0, 0, 0, 1, 0, 0, 0, 0];
            srv_fn(dev, r, svd.as_ptr(), srv_start);
            println!("after SRV@start reason={:#x}", reason(dev));
            poll6(dev, "defer11-srv");
        } else if mode == "rtv" {
            let rvd: [u32; 4] = [28, 4, 0, 0];
            rtv_fn(dev, r, rvd.as_ptr(), rtv_start);
            println!("after RTV@start reason={:#x}", reason(dev));
            poll6(dev, "defer11-rtv");
        } else if mode == "srv0" {
            let svd: [u32; 10] = [28, 4, 0x1688, 0, 0, 1, 0, 0, 0, 0];
            srv_fn(dev, r, svd.as_ptr(), srv_start);
            println!("after SRV(mip0,levels1) reason={:#x}", reason(dev));
            poll6(dev, "defer11-srv0");
        } else if mode == "ctl-depth" {
            let svd: [u32; 10] = [41, 4, 0x1688, 0, 0, 1, 0, 0, 0, 0];
            srv_fn(dev, r, svd.as_ptr(), srv_start);
            println!("after SRV R32F on depth40 reason={:#x}", reason(dev));
            poll6(dev, "defer11-ctl-depth");
        } else if mode == "srv-f1" {
            let svd: [u32; 10] = [28, 4, 0x1688, 0, 0, 1, 0, 0, 0, 0];
            srv_fn(dev, r, svd.as_ptr(), srv_start);
            println!("after SRV fmt28 mip0lvl1 flags1 reason={:#x}", reason(dev));
            poll6(dev, "defer11-srv-f1");
        } else if mode == "both" {
            let svd: [u32; 10] = [28, 4, 0, 0, 0, 1, 0, 0, 0, 0];
            srv_fn(dev, r, svd.as_ptr(), srv_start);
            println!("after SRV reason={:#x}", reason(dev));
            poll6(dev, "defer11-both-srv");
            let rvd: [u32; 4] = [28, 4, 0, 0];
            rtv_fn(dev, r, rvd.as_ptr(), rtv_start);
            println!("after RTV reason={:#x}", reason(dev));
            poll6(dev, "defer11-both-rtv");
        }
        let _ = (srv_heap, rtv_heap, srv_inc, rtv_inc);
    }
}

fn defer12(dev: *mut c_void) {
    #[repr(C)]
    struct HeapPropsPc { ty: u32, dimension: u32, min_lod: u32, creation_node: u32, visible_node: u32 }
    unsafe {
        let hp = HeapPropsPc { ty: 1, dimension: 0, min_lod: 0, creation_node: 1, visible_node: 1 };
        let create_committed: unsafe extern "system" fn(*mut c_void, *const HeapPropsPc, u32, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 27));
        // (dim,width,height,depth,mip,fmt,samples,layout,flags) top burst tuples after committed translation
        let tuples: [(u32, u64, u32, u16, u16, u32, u32, u32, u32); 60] = [
            (3, 2560, 1440, 1, 1, 28, 1, 0, 5),
            (4, 33, 33, 33, 1, 10, 1, 0, 5),
            (1, 57600, 1, 1, 1, 0, 1, 1, 4),
            (3, 1, 1, 1, 1, 3, 1, 0, 4),
            (3, 1, 1, 1, 1, 17, 1, 0, 4),
            (3, 256, 256, 1, 1, 34, 1, 0, 4),
            (1, 131072, 1, 1, 1, 0, 1, 1, 4),
            (3, 2048, 2048, 1, 12, 28, 1, 0, 5),
            (3, 256, 256, 1, 1, 10, 1, 0, 4),
            (1, 32768, 1, 1, 1, 0, 1, 1, 4),
            (3, 1280, 720, 1, 1, 26, 1, 0, 5),
            (1, 16384, 1, 1, 1, 0, 1, 1, 4),
            (1, 262144, 1, 1, 1, 0, 1, 1, 4),
            (3, 256, 256, 1, 1, 54, 1, 0, 4),
            (3, 1024, 1024, 1, 1, 28, 1, 0, 5),
            (3, 160, 90, 1, 1, 42, 1, 0, 4),
            (3, 1280, 720, 1, 1, 42, 1, 0, 4),
            (1, 11896236, 1, 1, 1, 0, 1, 1, 4),
            (4, 80, 45, 64, 1, 42, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 62, 1, 0, 1),
            (3, 3, 3, 1, 1, 42, 1, 0, 4),
            (1, 3686400, 1, 1, 1, 0, 1, 1, 4),
            (1, 655360, 1, 1, 1, 0, 1, 1, 4),
            (3, 80, 45, 1, 1, 42, 1, 0, 4),
            (3, 1024, 1024, 1, 1, 61, 1, 0, 5),
            (3, 1280, 720, 1, 1, 41, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 61, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 61, 1, 0, 1),
            (3, 1280, 720, 1, 1, 57, 1, 0, 4),
            (3, 1280, 720, 1, 1, 34, 1, 0, 4),
            (1, 28800, 1, 1, 1, 0, 1, 1, 4),
            (3, 2560, 1440, 1, 1, 26, 1, 0, 5),
            (3, 60, 34, 1, 1, 42, 1, 0, 4),
            (3, 3840, 2160, 1, 1, 87, 1, 0, 1),
            (1, 4, 1, 1, 1, 0, 1, 1, 4),
            (1, 32, 1, 1, 1, 0, 1, 1, 4),
            (1, 48, 1, 1, 1, 0, 1, 1, 4),
            (1, 24, 1, 1, 1, 0, 1, 1, 4),
            (2, 128, 1, 1, 1, 61, 1, 0, 0),
            (2, 32, 1, 1, 1, 61, 1, 0, 0),
            (1, 8000, 1, 1, 1, 0, 1, 1, 4),
            (1, 104, 1, 1, 1, 0, 1, 1, 0),
            (3, 1024, 1024, 1, 1, 19, 1, 0, 2),
            (3, 160, 90, 1, 1, 62, 1, 0, 4),
            (1, 25165824, 1, 1, 1, 0, 1, 1, 4),
            (3, 1320, 1320, 1, 1, 28, 1, 0, 1),
            (1, 4194304, 1, 1, 1, 0, 1, 1, 4),
            (3, 256, 256, 1, 8, 13, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 41, 1, 0, 4),
            (3, 1024, 1024, 1, 1, 10, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 53, 1, 0, 2),
            (3, 2560, 1440, 1, 1, 26, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 42, 1, 0, 5),
            (1, 3932160, 1, 1, 1, 0, 1, 1, 4),
            (1, 11059200, 1, 1, 1, 0, 1, 1, 4),
            (1, 115200, 1, 1, 1, 0, 1, 1, 4),
            (1, 7372800, 1, 1, 1, 0, 1, 1, 4),
            (3, 320, 180, 1, 1, 42, 1, 0, 4),
            (1, 11829970, 1, 1, 1, 0, 1, 1, 4),
            (3, 2560, 1440, 1, 1, 26, 1, 0, 4),
        ];
        let mut keep: Vec<*mut c_void> = Vec::new();
        for (i, t) in tuples.iter().enumerate() {
            let d = ResDesc { dimension: t.0, alignment: 0, width: t.1, height: t.2, depth_or_array: t.3, mip_levels: t.4, format: t.5, sample_count: t.6, sample_quality: 0, layout: t.7, flags: t.8 };
            let mut r = null_mut();
            let hr = create_committed(dev, &hp, 0, &d, 0, null_mut(), &IID_RESOURCE, &mut r);
            let reason = reason(dev);
            println!("t{i} dim={} {}x{}x{} mip={} fmt={} fl={} hr={hr:#x} reason={reason:#x}", t.0, t.1, t.2, t.3, t.4, t.5, t.8);
            if !r.is_null() { keep.push(r); }
            if reason != 0 { println!("REMOVED at tuple {i}"); return; }
        }
        println!("all 60 committed, polling 180s ({} kept)...", keep.len());
        for s in 0..1800 {
            let r = reason(dev);
            if r != 0 { println!("REMOVED at +{}ms reason={r:#010x}", s * 100); return; }
            Sleep(100);
        }
        println!("no removal in 180s");
        for r in keep { release(r); }
    }
}


fn defer13(dev: *mut c_void) {
    #[repr(C)]
    struct HeapPropsPc { ty: u32, dimension: u32, min_lod: u32, creation_node: u32, visible_node: u32 }
    #[repr(C)]
    struct QDesc { ty: u32, prio: i32, flags: u32, node: u32 }
    unsafe {
        let hp = HeapPropsPc { ty: 1, dimension: 0, min_lod: 0, creation_node: 1, visible_node: 1 };
        let create_committed: unsafe extern "system" fn(*mut c_void, *const HeapPropsPc, u32, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 27));
        let tuples: [(u32, u64, u32, u16, u16, u32, u32, u32, u32); 690] = [
            (1, 65536, 1, 1, 1, 0, 1, 1, 4),
            (1, 4, 1, 1, 1, 0, 1, 1, 4),
            (1, 32, 1, 1, 1, 0, 1, 1, 4),
            (1, 32, 1, 1, 1, 0, 1, 1, 4),
            (1, 16, 1, 1, 1, 0, 1, 1, 4),
            (1, 20, 1, 1, 1, 0, 1, 1, 4),
            (1, 2097152, 1, 1, 1, 0, 1, 1, 4),
            (1, 4, 1, 1, 1, 0, 1, 1, 4),
            (1, 524288, 1, 1, 1, 0, 1, 1, 4),
            (1, 4, 1, 1, 1, 0, 1, 1, 4),
            (1, 208, 1, 1, 1, 0, 1, 1, 0),
            (1, 12288, 1, 1, 1, 0, 1, 1, 4),
            (1, 48, 1, 1, 1, 0, 1, 1, 4),
            (1, 48, 1, 1, 1, 0, 1, 1, 4),
            (1, 48, 1, 1, 1, 0, 1, 1, 4),
            (1, 24, 1, 1, 1, 0, 1, 1, 4),
            (1, 24, 1, 1, 1, 0, 1, 1, 4),
            (1, 24, 1, 1, 1, 0, 1, 1, 4),
            (2, 128, 1, 1, 1, 61, 1, 0, 0),
            (2, 128, 1, 1, 1, 61, 1, 0, 0),
            (2, 128, 1, 1, 1, 61, 1, 0, 0),
            (2, 32, 1, 1, 1, 61, 1, 0, 0),
            (2, 32, 1, 1, 1, 61, 1, 0, 0),
            (2, 32, 1, 1, 1, 61, 1, 0, 0),
            (4, 32, 32, 36, 1, 42, 1, 0, 4),
            (1, 2211840, 1, 1, 1, 0, 1, 1, 4),
            (4, 32, 32, 36, 1, 42, 1, 0, 4),
            (1, 2211840, 1, 1, 1, 0, 1, 1, 4),
            (4, 64, 64, 1, 1, 42, 1, 0, 4),
            (1, 245760, 1, 1, 1, 0, 1, 1, 4),
            (4, 64, 64, 1, 1, 42, 1, 0, 4),
            (1, 245760, 1, 1, 1, 0, 1, 1, 4),
            (1, 64, 1, 1, 1, 0, 1, 1, 4),
            (1, 64, 1, 1, 1, 0, 1, 1, 4),
            (1, 230400, 1, 1, 1, 0, 1, 1, 4),
            (1, 1024, 1, 1, 1, 0, 1, 1, 4),
            (1, 32, 1, 1, 1, 0, 1, 1, 4),
            (1, 4096, 1, 1, 1, 0, 1, 1, 4),
            (1, 1434624, 1, 1, 1, 0, 1, 1, 4),
            (1, 40000, 1, 1, 1, 0, 1, 1, 4),
            (1, 8000, 1, 1, 1, 0, 1, 1, 4),
            (1, 8000, 1, 1, 1, 0, 1, 1, 4),
            (1, 8000, 1, 1, 1, 0, 1, 1, 4),
            (1, 104, 1, 1, 1, 0, 1, 1, 0),
            (1, 104, 1, 1, 1, 0, 1, 1, 0),
            (1, 104, 1, 1, 1, 0, 1, 1, 0),
            (1, 144, 1, 1, 1, 0, 1, 1, 0),
            (3, 32, 32, 1, 1, 61, 1, 0, 1),
            (3, 1, 1, 1, 1, 3, 1, 0, 4),
            (3, 1, 1, 1, 1, 3, 1, 0, 4),
            (3, 32, 32, 1, 6, 3, 1, 0, 4),
            (3, 1, 1, 1, 1, 17, 1, 0, 4),
            (3, 1, 1, 1, 1, 17, 1, 0, 4),
            (3, 32, 32, 1, 6, 17, 1, 0, 4),
            (3, 128, 128, 1, 1, 19, 1, 0, 2),
            (3, 1, 1, 1, 1, 3, 1, 0, 4),
            (3, 1, 1, 1, 1, 3, 1, 0, 4),
            (3, 64, 64, 1, 7, 3, 1, 0, 4),
            (3, 1, 1, 1, 1, 17, 1, 0, 4),
            (3, 1, 1, 1, 1, 17, 1, 0, 4),
            (3, 64, 64, 1, 7, 17, 1, 0, 4),
            (3, 256, 256, 1, 1, 19, 1, 0, 2),
            (3, 1, 1, 1, 1, 3, 1, 0, 4),
            (3, 1, 1, 1, 1, 3, 1, 0, 4),
            (3, 128, 128, 1, 8, 3, 1, 0, 4),
            (3, 1, 1, 1, 1, 17, 1, 0, 4),
            (3, 1, 1, 1, 1, 17, 1, 0, 4),
            (3, 128, 128, 1, 8, 17, 1, 0, 4),
            (3, 512, 512, 1, 1, 19, 1, 0, 2),
            (3, 1, 1, 1, 1, 3, 1, 0, 4),
            (3, 1, 1, 1, 1, 3, 1, 0, 4),
            (3, 256, 256, 1, 9, 3, 1, 0, 4),
            (3, 1, 1, 1, 1, 17, 1, 0, 4),
            (3, 1, 1, 1, 1, 17, 1, 0, 4),
            (3, 256, 256, 1, 9, 17, 1, 0, 4),
            (3, 1024, 1024, 1, 1, 19, 1, 0, 2),
            (3, 1, 1, 1, 1, 3, 1, 0, 4),
            (3, 1, 1, 1, 1, 3, 1, 0, 4),
            (3, 512, 512, 1, 10, 3, 1, 0, 4),
            (3, 1, 1, 1, 1, 17, 1, 0, 4),
            (3, 1, 1, 1, 1, 17, 1, 0, 4),
            (3, 512, 512, 1, 10, 17, 1, 0, 4),
            (3, 2048, 2048, 1, 1, 19, 1, 0, 2),
            (3, 2048, 2048, 1, 12, 28, 1, 0, 5),
            (3, 2048, 2048, 1, 12, 28, 1, 0, 5),
            (3, 2048, 2048, 1, 12, 28, 1, 0, 5),
            (3, 2048, 2048, 1, 12, 28, 1, 0, 5),
            (3, 2048, 2048, 1, 12, 29, 1, 0, 5),
            (3, 2048, 2048, 1, 12, 28, 1, 0, 5),
            (3, 2048, 2048, 1, 12, 28, 1, 0, 5),
            (3, 2048, 2048, 1, 12, 28, 1, 0, 5),
            (3, 2048, 2048, 1, 12, 28, 1, 0, 5),
            (3, 2048, 2048, 1, 12, 29, 1, 0, 5),
            (1, 52428800, 1, 1, 1, 0, 1, 1, 4),
            (1, 26214400, 1, 1, 1, 0, 1, 1, 4),
            (3, 2560, 1440, 1, 1, 34, 1, 0, 5),
            (3, 512, 512, 1, 1, 28, 1, 0, 5),
            (3, 256, 256, 1, 1, 34, 1, 0, 4),
            (3, 256, 256, 1, 1, 10, 1, 0, 4),
            (3, 256, 256, 1, 1, 10, 1, 0, 4),
            (3, 256, 256, 1, 1, 34, 1, 0, 4),
            (3, 256, 256, 1, 1, 34, 1, 0, 4),
            (3, 256, 256, 1, 1, 34, 1, 0, 4),
            (3, 256, 256, 1, 1, 10, 1, 0, 4),
            (3, 256, 256, 1, 1, 10, 1, 0, 4),
            (3, 256, 256, 1, 1, 34, 1, 0, 4),
            (3, 256, 256, 1, 1, 34, 1, 0, 4),
            (3, 256, 256, 1, 1, 10, 1, 0, 4),
            (3, 256, 256, 1, 1, 10, 1, 0, 4),
            (3, 256, 256, 1, 1, 34, 1, 0, 4),
            (3, 256, 256, 1, 1, 34, 1, 0, 4),
            (3, 256, 256, 1, 1, 10, 1, 0, 4),
            (3, 256, 256, 1, 1, 10, 1, 0, 4),
            (3, 256, 256, 1, 1, 34, 1, 0, 4),
            (3, 256, 256, 1, 1, 34, 1, 0, 4),
            (3, 1024, 1024, 1, 1, 51, 1, 0, 5),
            (3, 1024, 1024, 1, 1, 61, 1, 0, 5),
            (3, 512, 512, 1, 1, 41, 1, 0, 5),
            (3, 512, 512, 1, 1, 16, 1, 0, 5),
            (3, 256, 256, 1, 1, 54, 1, 0, 4),
            (3, 256, 256, 1, 1, 54, 1, 0, 4),
            (3, 256, 256, 1, 1, 54, 1, 0, 4),
            (3, 1024, 1024, 1, 1, 10, 1, 0, 5),
            (3, 1024, 1024, 1, 1, 53, 1, 0, 2),
            (3, 1024, 1024, 1, 1, 42, 1, 0, 1),
            (3, 1024, 1024, 1, 1, 54, 1, 0, 5),
            (3, 1024, 1024, 1, 1, 54, 1, 0, 5),
            (3, 1, 1, 1, 1, 41, 1, 0, 4),
            (3, 16, 16, 1, 1, 41, 1, 0, 4),
            (3, 512, 512, 1, 1, 41, 1, 0, 5),
            (3, 512, 512, 1, 1, 42, 1, 0, 1),
            (3, 512, 512, 1, 1, 42, 1, 0, 1),
            (3, 512, 512, 1, 1, 42, 1, 0, 5),
            (3, 512, 512, 1, 1, 2, 1, 0, 1),
            (3, 512, 512, 1, 1, 2, 1, 0, 1),
            (3, 512, 512, 1, 1, 2, 1, 0, 5),
            (3, 512, 512, 1, 1, 2, 1, 0, 5),
            (3, 1, 1, 1, 1, 41, 1, 0, 4),
            (3, 8, 8, 1, 1, 41, 1, 0, 4),
            (3, 256, 256, 1, 1, 41, 1, 0, 5),
            (3, 256, 256, 1, 1, 42, 1, 0, 1),
            (3, 256, 256, 1, 1, 42, 1, 0, 1),
            (3, 256, 256, 1, 1, 42, 1, 0, 5),
            (3, 256, 256, 1, 1, 2, 1, 0, 1),
            (3, 256, 256, 1, 1, 2, 1, 0, 1),
            (3, 256, 256, 1, 1, 2, 1, 0, 5),
            (3, 256, 256, 1, 1, 2, 1, 0, 5),
            (3, 160, 90, 1, 1, 62, 1, 0, 4),
            (3, 560, 16, 1, 1, 53, 1, 0, 2),
            (3, 560, 16, 1, 1, 29, 1, 0, 1),
            (3, 256, 256, 1, 1, 54, 1, 0, 4),
            (3, 512, 512, 1, 1, 34, 1, 0, 1),
            (3, 2048, 2048, 1, 1, 10, 1, 0, 5),
            (3, 2048, 2048, 1, 1, 34, 1, 0, 1),
            (3, 512, 512, 1, 1, 41, 1, 0, 1),
            (3, 2048, 2048, 1, 1, 39, 1, 0, 2),
            (3, 2048, 2048, 1, 1, 49, 1, 0, 5),
            (3, 4096, 4096, 1, 1, 61, 1, 0, 5),
            (3, 1024, 1024, 1, 1, 19, 1, 0, 2),
            (3, 384, 384, 1, 1, 10, 1, 0, 4),
            (4, 66, 66, 66, 1, 34, 1, 0, 4),
            (4, 66, 66, 66, 1, 34, 1, 0, 4),
            (4, 80, 45, 64, 1, 42, 1, 0, 4),
            (4, 80, 45, 64, 1, 42, 1, 0, 4),
            (4, 80, 45, 64, 1, 42, 1, 0, 4),
            (4, 80, 45, 64, 1, 42, 1, 0, 4),
            (4, 80, 45, 64, 1, 42, 1, 0, 4),
            (3, 192, 108, 1, 1, 42, 1, 0, 4),
            (3, 192, 108, 1, 1, 42, 1, 0, 4),
            (3, 32, 32, 1, 1, 42, 1, 0, 4),
            (3, 256, 64, 1, 1, 24, 1, 0, 4),
            (1, 1048576, 1, 1, 1, 0, 1, 1, 4),
            (1, 25165824, 1, 1, 1, 0, 1, 1, 4),
            (4, 64, 64, 64, 1, 10, 1, 0, 4),
            (4, 128, 128, 8, 1, 42, 1, 0, 4),
            (4, 256, 256, 16, 1, 28, 1, 0, 4),
            (3, 256, 256, 1, 1, 61, 1, 0, 4),
            (3, 256, 256, 1, 1, 61, 1, 0, 4),
            (3, 256, 256, 1, 1, 28, 1, 0, 4),
            (3, 256, 256, 1, 1, 26, 1, 0, 4),
            (1, 163840, 1, 1, 1, 0, 1, 1, 4),
            (1, 57600, 1, 1, 1, 0, 1, 1, 4),
            (3, 160, 90, 1, 1, 61, 1, 0, 1),
            (3, 160, 90, 1, 1, 61, 1, 0, 5),
            (1, 3686432, 1, 1, 1, 0, 1, 1, 4),
            (3, 2560, 1440, 1, 1, 17, 1, 0, 5),
            (1, 393216, 1, 1, 1, 0, 1, 1, 4),
            (3, 330, 330, 1, 1, 17, 1, 0, 4),
            (3, 1320, 1320, 1, 1, 28, 1, 0, 1),
            (3, 1320, 1320, 1, 1, 28, 1, 0, 1),
            (3, 1320, 1320, 1, 1, 28, 1, 0, 1),
            (3, 1024, 1024, 1, 1, 118, 1, 0, 2),
            (3, 128, 128, 1, 5, 26, 1, 0, 4),
            (3, 128, 128, 1, 7, 10, 1, 0, 5),
            (1, 4194304, 1, 1, 1, 0, 1, 1, 4),
            (3, 256, 256, 1, 1, 54, 1, 0, 4),
            (3, 256, 256, 1, 1, 54, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 28, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 28, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 28, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 28, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 28, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 28, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 29, 1, 0, 5),
            (1, 11010048, 1, 1, 1, 0, 1, 1, 4),
            (1, 98304, 1, 1, 1, 0, 1, 1, 4),
            (1, 384, 1, 1, 1, 0, 1, 1, 4),
            (3, 2560, 1440, 1, 1, 28, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 28, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 29, 1, 0, 1),
            (1, 1048576, 1, 1, 1, 0, 1, 1, 4),
            (1, 67108864, 1, 1, 1, 0, 1, 1, 4),
            (1, 2097152, 1, 1, 1, 0, 1, 1, 4),
            (1, 9437184, 1, 1, 1, 0, 1, 1, 4),
            (1, 25165824, 1, 1, 1, 0, 1, 1, 4),
            (1, 37748736, 1, 1, 1, 0, 1, 1, 4),
            (1, 460800, 1, 1, 1, 0, 1, 1, 4),
            (1, 921600, 1, 1, 1, 0, 1, 1, 4),
            (3, 2560, 1440, 1, 1, 3, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 19, 1, 0, 6),
            (3, 1024, 1024, 1, 10, 51, 1, 0, 4),
            (3, 512, 512, 1, 9, 51, 1, 0, 4),
            (3, 256, 256, 1, 8, 51, 1, 0, 4),
            (3, 256, 256, 1, 8, 51, 1, 0, 4),
            (3, 256, 256, 1, 8, 13, 1, 0, 4),
            (3, 256, 256, 1, 8, 13, 1, 0, 4),
            (3, 256, 256, 1, 8, 13, 1, 0, 4),
            (3, 160, 90, 1, 1, 62, 1, 0, 4),
            (3, 1280, 720, 1, 1, 41, 1, 0, 4),
            (3, 1280, 720, 1, 1, 19, 1, 0, 2),
            (3, 1280, 720, 1, 2, 41, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 41, 1, 0, 4),
            (3, 1024, 1024, 1, 1, 42, 1, 0, 1),
            (3, 1024, 1024, 1, 1, 10, 1, 0, 1),
            (3, 1024, 1024, 1, 1, 19, 1, 0, 2),
            (3, 512, 512, 1, 4, 10, 1, 0, 4),
            (1, 512, 1, 1, 1, 0, 1, 1, 4),
            (1, 2048, 1, 1, 1, 0, 1, 1, 4),
            (1, 8192, 1, 1, 1, 0, 1, 1, 4),
            (1, 32768, 1, 1, 1, 0, 1, 1, 4),
            (3, 16, 16, 1, 1, 57, 1, 0, 4),
            (3, 64, 64, 1, 1, 42, 1, 0, 4),
            (3, 1024, 1024, 1, 1, 53, 1, 0, 2),
            (3, 1024, 1024, 1, 1, 28, 1, 0, 5),
            (3, 1024, 1024, 1, 1, 28, 1, 0, 5),
            (3, 1024, 1024, 1, 1, 34, 1, 0, 5),
            (3, 1024, 1024, 1, 1, 28, 1, 0, 5),
            (3, 1024, 1024, 1, 1, 28, 1, 0, 5),
            (3, 1024, 1024, 1, 1, 28, 1, 0, 5),
            (3, 1024, 1024, 1, 1, 28, 1, 0, 5),
            (3, 1024, 1024, 1, 1, 29, 1, 0, 5),
            (3, 1024, 1024, 1, 1, 10, 1, 0, 1),
            (3, 1024, 1024, 1, 1, 10, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 61, 1, 0, 5),
            (3, 512, 2048, 1, 3, 56, 1, 0, 4),
            (3, 128, 512, 1, 8, 35, 1, 0, 4),
            (3, 128, 512, 1, 8, 35, 1, 0, 4),
            (3, 1024, 4096, 1, 3, 56, 1, 0, 4),
            (3, 256, 1024, 1, 8, 35, 1, 0, 4),
            (3, 256, 1024, 1, 8, 35, 1, 0, 4),
            (3, 1024, 4096, 1, 1, 53, 1, 0, 2),
            (3, 2560, 1440, 1, 1, 86, 1, 0, 5),
            (3, 64, 64, 1, 1, 41, 1, 0, 1),
            (3, 64, 64, 1, 1, 53, 1, 0, 2),
            (3, 2560, 1440, 1, 1, 17, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 19, 1, 0, 6),
            (3, 160, 90, 1, 1, 42, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 53, 1, 0, 2),
            (3, 2560, 1440, 1, 1, 28, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 28, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 34, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 28, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 28, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 28, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 28, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 29, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 26, 1, 0, 1),
            (3, 160, 90, 1, 1, 42, 1, 0, 4),
            (3, 80, 45, 1, 1, 16, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 42, 1, 0, 5),
            (1, 1216000, 1, 1, 1, 0, 1, 1, 4),
            (1, 13000, 1, 1, 1, 0, 1, 1, 4),
            (1, 1216000, 1, 1, 1, 0, 1, 1, 4),
            (3, 2560, 1440, 1, 1, 61, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 42, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 57, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 62, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 61, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 53, 1, 0, 2),
            (3, 2560, 1440, 1, 1, 39, 1, 0, 2),
            (3, 1024, 1024, 1, 1, 61, 1, 0, 5),
            (3, 1024, 1024, 1, 1, 61, 1, 0, 5),
            (3, 512, 512, 1, 1, 61, 1, 0, 5),
            (3, 256, 256, 1, 1, 61, 1, 0, 5),
            (3, 512, 512, 1, 1, 53, 1, 0, 2),
            (1, 1452, 1, 1, 1, 0, 1, 1, 4),
            (1, 334444, 1, 1, 1, 0, 1, 1, 4),
            (3, 2560, 1440, 1, 1, 61, 1, 0, 5),
            (1, 16384, 1, 1, 1, 0, 1, 1, 4),
            (1, 640, 1, 1, 1, 0, 1, 1, 4),
            (1, 524288, 1, 1, 1, 0, 1, 1, 4),
            (3, 256, 256, 1, 1, 56, 1, 0, 1),
            (3, 1024, 1024, 1, 1, 61, 1, 0, 5),
            (3, 1024, 1024, 1, 6, 49, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 41, 1, 0, 4),
            (3, 3, 3, 1, 1, 42, 1, 0, 4),
            (1, 57600, 1, 1, 1, 0, 1, 1, 4),
            (1, 57600, 1, 1, 1, 0, 1, 1, 4),
            (1, 57600, 1, 1, 1, 0, 1, 1, 4),
            (1, 57600, 1, 1, 1, 0, 1, 1, 4),
            (1, 57600, 1, 1, 1, 0, 1, 1, 4),
            (1, 57600, 1, 1, 1, 0, 1, 1, 4),
            (1, 3932160, 1, 1, 1, 0, 1, 1, 4),
            (3, 1280, 720, 1, 1, 57, 1, 0, 4),
            (1, 3686400, 1, 1, 1, 0, 1, 1, 4),
            (3, 1280, 720, 1, 1, 42, 1, 0, 4),
            (3, 1280, 720, 1, 1, 41, 1, 0, 4),
            (3, 1280, 720, 1, 1, 42, 1, 0, 4),
            (3, 1280, 720, 1, 1, 34, 1, 0, 4),
            (1, 11059200, 1, 1, 1, 0, 1, 1, 4),
            (3, 1280, 720, 1, 1, 26, 1, 0, 5),
            (1, 3686400, 1, 1, 1, 0, 1, 1, 4),
            (1, 7864320, 1, 1, 1, 0, 1, 1, 4),
            (1, 60, 1, 1, 1, 0, 1, 1, 4),
            (3, 2560, 1440, 1, 1, 28, 1, 0, 4),
            (1, 115200, 1, 1, 1, 0, 1, 1, 4),
            (1, 28800, 1, 1, 1, 0, 1, 1, 4),
            (1, 7372800, 1, 1, 1, 0, 1, 1, 4),
            (1, 3686400, 1, 1, 1, 0, 1, 1, 4),
            (1, 7372800, 1, 1, 1, 0, 1, 1, 4),
            (1, 57600, 1, 1, 1, 0, 1, 1, 4),
            (1, 7372800, 1, 1, 1, 0, 1, 1, 4),
            (1, 22118400, 1, 1, 1, 0, 1, 1, 4),
            (3, 320, 180, 1, 1, 34, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 24, 1, 0, 4),
            (1, 655360, 1, 1, 1, 0, 1, 1, 4),
            (1, 655360, 1, 1, 1, 0, 1, 1, 4),
            (1, 131072, 1, 1, 1, 0, 1, 1, 4),
            (1, 131072, 1, 1, 1, 0, 1, 1, 4),
            (1, 131072, 1, 1, 1, 0, 1, 1, 4),
            (1, 131072, 1, 1, 1, 0, 1, 1, 4),
            (1, 262144, 1, 1, 1, 0, 1, 1, 4),
            (1, 262144, 1, 1, 1, 0, 1, 1, 4),
            (1, 262144, 1, 1, 1, 0, 1, 1, 4),
            (1, 262144, 1, 1, 1, 0, 1, 1, 4),
            (1, 262144, 1, 1, 1, 0, 1, 1, 4),
            (1, 262144, 1, 1, 1, 0, 1, 1, 4),
            (1, 262144, 1, 1, 1, 0, 1, 1, 4),
            (1, 131072, 1, 1, 1, 0, 1, 1, 4),
            (1, 131072, 1, 1, 1, 0, 1, 1, 4),
            (1, 16384, 1, 1, 1, 0, 1, 1, 4),
            (1, 16384, 1, 1, 1, 0, 1, 1, 4),
            (1, 4194304, 1, 1, 1, 0, 1, 1, 4),
            (1, 12582912, 1, 1, 1, 0, 1, 1, 4),
            (1, 163840, 1, 1, 1, 0, 1, 1, 4),
            (1, 655360, 1, 1, 1, 0, 1, 1, 4),
            (1, 655360, 1, 1, 1, 0, 1, 1, 4),
            (1, 16384, 1, 1, 1, 0, 1, 1, 4),
            (1, 16384, 1, 1, 1, 0, 1, 1, 4),
            (1, 16384, 1, 1, 1, 0, 1, 1, 4),
            (1, 16384, 1, 1, 1, 0, 1, 1, 4),
            (1, 32768, 1, 1, 1, 0, 1, 1, 4),
            (1, 32768, 1, 1, 1, 0, 1, 1, 4),
            (1, 32768, 1, 1, 1, 0, 1, 1, 4),
            (1, 32768, 1, 1, 1, 0, 1, 1, 4),
            (1, 32768, 1, 1, 1, 0, 1, 1, 4),
            (1, 32768, 1, 1, 1, 0, 1, 1, 4),
            (1, 32768, 1, 1, 1, 0, 1, 1, 4),
            (3, 1280, 720, 1, 1, 62, 1, 0, 5),
            (3, 20, 12, 1, 1, 62, 1, 0, 4),
            (3, 20, 12, 1, 1, 42, 1, 0, 4),
            (3, 160, 90, 1, 1, 62, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 118, 1, 0, 6),
            (3, 2560, 1440, 1, 1, 61, 1, 0, 1),
            (4, 320, 180, 13, 1, 42, 1, 0, 4),
            (3, 320, 180, 1, 1, 57, 1, 0, 4),
            (3, 320, 180, 1, 1, 57, 1, 0, 4),
            (3, 320, 180, 1, 1, 42, 1, 0, 4),
            (3, 80, 45, 1, 1, 42, 1, 0, 4),
            (3, 80, 45, 1, 1, 62, 1, 0, 4),
            (3, 128, 128, 6, 1, 24, 1, 0, 4),
            (3, 128, 128, 6, 1, 42, 1, 0, 4),
            (3, 64, 64, 6, 1, 24, 1, 0, 4),
            (3, 64, 64, 6, 1, 42, 1, 0, 4),
            (3, 80, 45, 1, 1, 42, 1, 0, 4),
            (3, 80, 45, 1, 1, 42, 1, 0, 4),
            (4, 80, 45, 192, 1, 42, 1, 0, 4),
            (4, 160, 90, 68, 1, 42, 1, 0, 4),
            (3, 160, 90, 1, 1, 42, 1, 0, 4),
            (3, 160, 90, 1, 1, 42, 1, 0, 4),
            (4, 160, 90, 68, 1, 26, 1, 0, 4),
            (1, 655360, 1, 1, 1, 0, 1, 1, 4),
            (1, 8388608, 1, 1, 1, 0, 1, 1, 4),
            (1, 25165824, 1, 1, 1, 0, 1, 1, 4),
            (1, 131072, 1, 1, 1, 0, 1, 1, 4),
            (1, 131072, 1, 1, 1, 0, 1, 1, 4),
            (1, 393216, 1, 1, 1, 0, 1, 1, 4),
            (4, 32, 16, 64, 1, 54, 1, 0, 4),
            (1, 196608, 1, 1, 1, 0, 1, 1, 4),
            (1, 11829970, 1, 1, 1, 0, 1, 1, 4),
            (1, 8388608, 1, 1, 1, 0, 1, 1, 4),
            (1, 11829970, 1, 1, 1, 0, 1, 1, 4),
            (1, 4194304, 1, 1, 1, 0, 1, 1, 4),
            (3, 1280, 720, 1, 4, 10, 1, 0, 4),
            (1, 1800, 1, 1, 1, 0, 1, 1, 4),
            (1, 7200, 1, 1, 1, 0, 1, 1, 4),
            (1, 28800, 1, 1, 1, 0, 1, 1, 4),
            (1, 115200, 1, 1, 1, 0, 1, 1, 4),
            (3, 40, 23, 1, 1, 57, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 42, 1, 0, 1),
            (1, 11896236, 1, 1, 1, 0, 1, 1, 4),
            (1, 11896236, 1, 1, 1, 0, 1, 1, 4),
            (1, 11862740, 1, 1, 1, 0, 1, 1, 4),
            (1, 28800, 1, 1, 1, 0, 1, 1, 4),
            (3, 2048, 456, 1, 1, 42, 1, 0, 4),
            (1, 11829970, 1, 1, 1, 0, 1, 1, 4),
            (1, 131072, 1, 1, 1, 0, 1, 1, 4),
            (4, 32, 16, 64, 1, 28, 1, 0, 4),
            (4, 32, 16, 64, 1, 26, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 26, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 62, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 26, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 26, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 42, 1, 0, 4),
            (3, 1280, 720, 1, 1, 57, 1, 0, 4),
            (3, 320, 180, 1, 1, 34, 1, 0, 4),
            (1, 230400, 1, 1, 1, 0, 1, 1, 4),
            (3, 2560, 1440, 1, 1, 49, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 10, 1, 0, 4),
            (3, 15360, 180, 1, 1, 42, 1, 0, 5),
            (3, 4096, 3640, 1, 1, 62, 1, 0, 5),
            (3, 4096, 3640, 1, 1, 62, 1, 0, 5),
            (3, 20, 12, 1, 1, 61, 1, 0, 4),
            (3, 160, 90, 1, 1, 61, 1, 0, 4),
            (1, 5529600, 1, 1, 1, 0, 1, 1, 4),
            (1, 8294400, 1, 1, 1, 0, 1, 1, 4),
            (3, 256, 256, 1, 1, 49, 1, 0, 1),
            (3, 1280, 720, 1, 4, 10, 1, 0, 4),
            (1, 1800, 1, 1, 1, 0, 1, 1, 4),
            (1, 7200, 1, 1, 1, 0, 1, 1, 4),
            (1, 28800, 1, 1, 1, 0, 1, 1, 4),
            (1, 115200, 1, 1, 1, 0, 1, 1, 4),
            (3, 40, 23, 1, 1, 57, 1, 0, 4),
            (3, 2048, 2048, 1, 1, 42, 1, 0, 4),
            (3, 1280, 720, 1, 1, 34, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 3, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 49, 1, 0, 1),
            (3, 1280, 720, 1, 1, 49, 1, 0, 4),
            (3, 3, 3, 1, 1, 42, 1, 0, 4),
            (3, 3, 3, 1, 1, 42, 1, 0, 4),
            (3, 3, 3, 1, 1, 42, 1, 0, 4),
            (1, 57600, 1, 1, 1, 0, 1, 1, 4),
            (1, 57600, 1, 1, 1, 0, 1, 1, 4),
            (1, 3932160, 1, 1, 1, 0, 1, 1, 4),
            (3, 1280, 720, 1, 1, 42, 1, 0, 4),
            (3, 1, 1, 1, 1, 42, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 62, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 62, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 62, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 53, 1, 0, 2),
            (3, 2560, 1440, 1, 1, 49, 1, 0, 1),
            (3, 160, 90, 1, 1, 34, 1, 0, 4),
            (3, 160, 90, 1, 1, 34, 1, 0, 4),
            (3, 1280, 720, 1, 1, 54, 1, 0, 4),
            (3, 1280, 720, 1, 1, 24, 1, 0, 5),
            (1, 58880, 1, 1, 1, 0, 1, 1, 4),
            (3, 1280, 720, 1, 1, 26, 1, 0, 1),
            (3, 1280, 720, 1, 1, 26, 1, 0, 5),
            (3, 1280, 720, 1, 1, 26, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 26, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 10, 1, 0, 4),
            (1, 11896236, 1, 1, 1, 0, 1, 1, 4),
            (1, 11896236, 1, 1, 1, 0, 1, 1, 4),
            (3, 1280, 720, 1, 1, 57, 1, 0, 4),
            (1, 3686400, 1, 1, 1, 0, 1, 1, 4),
            (3, 2560, 1440, 1, 1, 26, 1, 0, 5),
            (3, 1280, 720, 1, 1, 41, 1, 0, 4),
            (3, 1280, 720, 1, 1, 34, 1, 0, 4),
            (1, 11059200, 1, 1, 1, 0, 1, 1, 4),
            (3, 1280, 720, 1, 1, 26, 1, 0, 5),
            (3, 60, 34, 1, 1, 42, 1, 0, 4),
            (3, 60, 34, 1, 1, 42, 1, 0, 4),
            (3, 60, 34, 1, 1, 42, 1, 0, 4),
            (3, 60, 34, 1, 1, 42, 1, 0, 4),
            (4, 60, 34, 512, 1, 54, 1, 0, 4),
            (4, 60, 34, 512, 1, 56, 1, 0, 4),
            (3, 60, 34, 1, 1, 41, 1, 0, 4),
            (3, 480, 270, 1, 1, 16, 1, 0, 4),
            (3, 480, 270, 1, 1, 54, 1, 0, 4),
            (3, 480, 270, 1, 1, 10, 1, 0, 5),
            (3, 480, 270, 1, 1, 10, 1, 0, 4),
            (3, 480, 270, 1, 1, 41, 1, 0, 4),
            (3, 480, 270, 1, 1, 24, 1, 0, 4),
            (3, 480, 270, 1, 1, 10, 1, 0, 5),
            (3, 480, 270, 1, 1, 24, 1, 0, 4),
            (3, 480, 270, 1, 1, 10, 1, 0, 5),
            (3, 960, 540, 1, 1, 41, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 17, 1, 0, 5),
            (3, 480, 270, 1, 1, 54, 1, 0, 4),
            (3, 960, 540, 1, 1, 54, 1, 0, 4),
            (3, 80, 45, 1, 1, 54, 1, 0, 4),
            (4, 80, 45, 64, 1, 54, 1, 0, 4),
            (4, 80, 45, 64, 1, 61, 1, 0, 4),
            (4, 160, 90, 68, 1, 24, 1, 0, 4),
            (4, 160, 90, 68, 1, 26, 1, 0, 4),
            (3, 3, 3, 1, 1, 42, 1, 0, 4),
            (1, 57600, 1, 1, 1, 0, 1, 1, 4),
            (1, 57600, 1, 1, 1, 0, 1, 1, 4),
            (1, 3932160, 1, 1, 1, 0, 1, 1, 4),
            (3, 1280, 720, 1, 1, 57, 1, 0, 4),
            (3, 1280, 720, 1, 1, 42, 1, 0, 4),
            (3, 1, 1, 1, 1, 42, 1, 0, 4),
            (1, 11059200, 1, 1, 1, 0, 1, 1, 4),
            (3, 2560, 1440, 1, 1, 61, 1, 0, 5),
            (3, 1280, 720, 1, 1, 42, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 61, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 16, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 41, 1, 0, 1),
            (3, 640, 1440, 1, 1, 42, 1, 0, 5),
            (1, 11896236, 1, 1, 1, 0, 1, 1, 4),
            (1, 11896236, 1, 1, 1, 0, 1, 1, 4),
            (1, 3686400, 1, 1, 1, 0, 1, 1, 4),
            (3, 1280, 720, 1, 1, 41, 1, 0, 4),
            (3, 1280, 720, 1, 1, 34, 1, 0, 4),
            (3, 1280, 720, 1, 1, 26, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 10, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 41, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 26, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 62, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 115, 1, 0, 1),
            (3, 640, 360, 1, 1, 54, 1, 0, 1),
            (3, 160, 90, 1, 5, 54, 1, 0, 4),
            (3, 160, 90, 1, 5, 54, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 19, 1, 0, 2),
            (3, 1280, 720, 1, 5, 26, 1, 0, 4),
            (3, 2560, 1440, 1, 6, 26, 1, 0, 4),
            (3, 1280, 720, 1, 1, 24, 1, 0, 4),
            (3, 1280, 720, 1, 1, 26, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 26, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 61, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 19, 1, 0, 2),
            (3, 80, 45, 1, 1, 54, 1, 0, 5),
            (3, 80, 45, 1, 1, 49, 1, 0, 5),
            (3, 80, 45, 1, 1, 28, 1, 0, 5),
            (3, 160, 90, 1, 1, 54, 1, 0, 5),
            (3, 160, 90, 1, 1, 49, 1, 0, 5),
            (3, 160, 90, 1, 1, 28, 1, 0, 5),
            (3, 320, 180, 1, 1, 54, 1, 0, 5),
            (3, 320, 180, 1, 1, 49, 1, 0, 5),
            (3, 320, 180, 1, 1, 28, 1, 0, 5),
            (3, 640, 360, 1, 1, 54, 1, 0, 5),
            (3, 640, 360, 1, 1, 49, 1, 0, 5),
            (3, 640, 360, 1, 1, 28, 1, 0, 5),
            (3, 1280, 720, 1, 1, 54, 1, 0, 5),
            (3, 1280, 720, 1, 1, 49, 1, 0, 5),
            (3, 1280, 720, 1, 1, 28, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 28, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 49, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 28, 1, 0, 5),
            (3, 3840, 2160, 1, 1, 28, 1, 0, 1),
            (3, 3840, 2160, 1, 1, 19, 1, 0, 2),
            (3, 1280, 720, 1, 1, 10, 1, 0, 1),
            (3, 1280, 720, 1, 1, 10, 1, 0, 1),
            (3, 1280, 720, 1, 1, 42, 1, 0, 4),
            (3, 80, 45, 1, 1, 42, 1, 0, 4),
            (3, 160, 90, 1, 1, 42, 1, 0, 4),
            (3, 320, 180, 1, 1, 42, 1, 0, 4),
            (3, 640, 360, 1, 1, 42, 1, 0, 4),
            (3, 40, 23, 1, 1, 42, 1, 0, 4),
            (3, 80, 45, 1, 1, 42, 1, 0, 4),
            (3, 160, 90, 1, 1, 42, 1, 0, 4),
            (3, 320, 180, 1, 1, 42, 1, 0, 4),
            (3, 640, 360, 1, 1, 42, 1, 0, 4),
            (3, 320, 180, 1, 1, 87, 1, 0, 1),
            (3, 54, 30, 1, 1, 26, 1, 0, 5),
            (3, 54, 30, 1, 1, 26, 1, 0, 5),
            (3, 160, 90, 1, 1, 26, 1, 0, 5),
            (3, 1, 1, 1, 1, 10, 1, 0, 4),
            (3, 10, 6, 1, 1, 10, 1, 0, 4),
            (3, 1280, 720, 1, 1, 34, 1, 0, 4),
            (3, 1280, 720, 1, 1, 61, 1, 0, 4),
            (3, 1280, 720, 1, 1, 61, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 61, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 42, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 19, 1, 0, 2),
            (3, 1280, 720, 1, 1, 42, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 10, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 49, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 28, 1, 0, 5),
            (3, 54, 720, 1, 1, 26, 1, 0, 5),
            (3, 1280, 720, 1, 1, 10, 1, 0, 5),
            (3, 1280, 720, 1, 1, 41, 1, 0, 5),
            (3, 1280, 720, 1, 1, 54, 1, 0, 5),
            (3, 1280, 720, 1, 1, 26, 1, 0, 5),
            (3, 1280, 720, 1, 1, 26, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 28, 1, 0, 4),
            (3, 2560, 1440, 1, 1, 10, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 10, 1, 0, 5),
            (3, 320, 180, 1, 1, 54, 1, 0, 1),
            (3, 320, 180, 1, 1, 26, 1, 0, 1),
            (3, 640, 360, 1, 1, 26, 1, 0, 1),
            (3, 1280, 720, 1, 1, 26, 1, 0, 5),
            (3, 1280, 720, 1, 1, 10, 1, 0, 5),
            (3, 1280, 720, 1, 1, 10, 1, 0, 1),
            (3, 160, 90, 1, 1, 10, 1, 0, 5),
            (3, 160, 90, 1, 1, 10, 1, 0, 5),
            (3, 160, 1440, 1, 1, 10, 1, 0, 5),
            (3, 10, 5, 1, 1, 26, 1, 0, 1),
            (3, 20, 11, 1, 1, 26, 1, 0, 1),
            (3, 40, 22, 1, 1, 26, 1, 0, 1),
            (3, 80, 45, 1, 1, 26, 1, 0, 5),
            (3, 160, 90, 1, 1, 26, 1, 0, 5),
            (3, 320, 180, 1, 1, 26, 1, 0, 5),
            (3, 640, 360, 1, 1, 26, 1, 0, 5),
            (3, 1280, 720, 1, 1, 26, 1, 0, 5),
            (3, 640, 360, 1, 1, 42, 1, 0, 5),
            (3, 640, 360, 1, 1, 26, 1, 0, 1),
            (3, 640, 360, 1, 8, 26, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 35, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 35, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 26, 1, 0, 1),
            (4, 33, 33, 33, 1, 10, 1, 0, 5),
            (4, 33, 33, 33, 1, 10, 1, 0, 5),
            (4, 33, 33, 33, 1, 10, 1, 0, 5),
            (4, 33, 33, 33, 1, 10, 1, 0, 5),
            (4, 33, 33, 33, 1, 10, 1, 0, 5),
            (4, 33, 33, 33, 1, 10, 1, 0, 5),
            (4, 33, 33, 33, 1, 10, 1, 0, 5),
            (4, 33, 33, 33, 1, 10, 1, 0, 5),
            (4, 33, 33, 33, 1, 10, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 87, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 87, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 24, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 26, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 24, 1, 0, 1),
            (3, 320, 180, 1, 1, 61, 1, 0, 1),
            (3, 320, 180, 1, 1, 24, 1, 0, 1),
            (3, 320, 180, 1, 1, 24, 1, 0, 1),
            (3, 2560, 1440, 1, 1, 39, 1, 0, 2),
            (3, 2560, 1440, 1, 1, 24, 1, 0, 5),
            (3, 60, 33, 1, 1, 26, 1, 0, 5),
            (3, 120, 67, 1, 1, 26, 1, 0, 5),
            (3, 240, 134, 1, 1, 26, 1, 0, 5),
            (3, 480, 268, 1, 1, 26, 1, 0, 5),
            (3, 960, 536, 1, 1, 26, 1, 0, 5),
            (3, 1920, 1072, 1, 1, 26, 1, 0, 1),
            (3, 1920, 1072, 1, 1, 26, 1, 0, 1),
            (3, 3840, 2160, 1, 1, 26, 1, 0, 1),
            (3, 640, 360, 1, 1, 24, 1, 0, 1),
            (3, 1280, 720, 1, 1, 24, 1, 0, 1),
            (3, 1280, 720, 1, 1, 24, 1, 0, 1),
            (3, 80, 45, 1, 1, 54, 1, 0, 5),
            (3, 80, 45, 1, 1, 24, 1, 0, 5),
            (3, 160, 90, 1, 1, 54, 1, 0, 5),
            (3, 160, 90, 1, 1, 24, 1, 0, 5),
            (3, 320, 180, 1, 1, 54, 1, 0, 5),
            (3, 320, 180, 1, 1, 24, 1, 0, 5),
            (3, 640, 360, 1, 1, 54, 1, 0, 5),
            (3, 640, 360, 1, 1, 24, 1, 0, 5),
            (3, 1280, 720, 1, 1, 54, 1, 0, 5),
            (3, 1280, 720, 1, 1, 24, 1, 0, 5),
            (3, 3840, 2160, 1, 1, 24, 1, 0, 5),
            (3, 80, 45, 1, 1, 24, 1, 0, 5),
            (3, 160, 90, 1, 1, 24, 1, 0, 5),
            (3, 320, 180, 1, 1, 24, 1, 0, 5),
            (3, 640, 360, 1, 1, 24, 1, 0, 5),
            (3, 1280, 720, 1, 1, 24, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 24, 1, 0, 5),
            (4, 33, 33, 33, 1, 10, 1, 0, 5),
            (4, 33, 33, 33, 1, 10, 1, 0, 5),
            (3, 2560, 1440, 1, 1, 87, 1, 0, 1),
            (3, 896, 896, 1, 1, 28, 1, 0, 1),
            (3, 994, 624, 1, 1, 19, 1, 0, 2),
            (3, 994, 624, 1, 1, 87, 1, 0, 5),
            (3, 994, 624, 1, 1, 87, 1, 0, 1),
            (3, 994, 624, 1, 1, 87, 1, 0, 1),
            (3, 3840, 2160, 1, 1, 19, 1, 0, 2),
            (3, 3840, 2160, 1, 1, 87, 1, 0, 1),
            (3, 3840, 2160, 1, 1, 87, 1, 0, 5),
            (3, 3840, 2160, 1, 1, 87, 1, 0, 1),
            (3, 3840, 2160, 1, 1, 87, 1, 0, 1),
            (4, 33, 33, 33, 1, 10, 1, 0, 5),
            (4, 33, 33, 33, 1, 10, 1, 0, 5),
            (3, 120, 67, 1, 1, 24, 1, 0, 5),
            (3, 240, 135, 1, 1, 24, 1, 0, 5),
            (3, 480, 270, 1, 1, 24, 1, 0, 5),
            (3, 960, 540, 1, 1, 24, 1, 0, 5),
            (3, 1920, 1080, 1, 1, 24, 1, 0, 5),
            (3, 3840, 2160, 1, 1, 26, 1, 0, 1),
            (3, 3840, 2160, 1, 1, 87, 1, 0, 1)
        ];
        let mut keep: Vec<*mut c_void> = Vec::new();
        for (i, t) in tuples.iter().enumerate() {
            let d = ResDesc { dimension: t.0, alignment: 0, width: t.1, height: t.2, depth_or_array: t.3, mip_levels: t.4, format: t.5, sample_count: t.6, sample_quality: 0, layout: t.7, flags: t.8 };
            let mut r = null_mut();
            let hr = create_committed(dev, &hp, 0, &d, 0, null_mut(), &IID_RESOURCE, &mut r);
            if !r.is_null() { keep.push(r); }
            if i % 100 == 99 {
                println!("i={} hr={:#x} reason={:#x}", i + 1, hr, reason(dev));
                if reason(dev) != 0 { println!("REMOVED at i={}", i + 1); return; }
            }
        }
        println!("burst replay done kept={} reason={:#x}", keep.len(), reason(dev));
        // sync point: queue create + signal + fence wait
        let create_fence: unsafe extern "system" fn(*mut c_void, u64, u32, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 36));
        let mut fence = null_mut();
        create_fence(dev, 0, 0, &IID_FENCE, &mut fence);
        let qd = QDesc { ty: 0, prio: 0, flags: 0, node: 0 };
        let create_q: unsafe extern "system" fn(*mut c_void, *const QDesc, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(vt(dev, 8));
        let mut q = null_mut();
        let hr = create_q(dev, &qd, &IID_QUEUE, &mut q);
        println!("checkpoint queue hr={hr:#x} reason={:#x}", reason(dev));
        if !q.is_null() && !fence.is_null() {
            let qvt = *(q as *const *const usize);
            let signal: unsafe extern "system" fn(*mut c_void, *mut c_void, u64) -> i32 =
                core::mem::transmute(*qvt.add(14));
            let hr = signal(q, fence, 1);
            println!("signal hr={hr:#x} reason={:#x}", reason(dev));
            let fvt = *(fence as *const *const usize);
            let set_ev: unsafe extern "system" fn(*mut c_void, u64, *mut c_void) -> i32 =
                core::mem::transmute(*fvt.add(8));
            let ev = { extern "system" { fn CreateEventW(a: *mut c_void, m: i32, i: i32, n: *const u16) -> *mut c_void; } CreateEventW(null_mut(), 1, 0, null_mut()) };
            let hr = set_ev(fence, 1, ev);
            println!("setevent hr={hr:#x} reason={:#x}", reason(dev));
        }
        println!("polling 180s...");
        for s in 0..1800 {
            let r = reason(dev);
            if r != 0 { println!("REMOVED at +{}ms reason={r:#010x}", s * 100); return; }
            Sleep(100);
        }
        println!("no removal in 180s");
        for r in keep { release(r); }
    }
}

fn main() {
    let arg = std::env::args().nth(1).unwrap_or_else(|| "heapstart".into());
    println!("candidate={arg}");
    if arg == "dred" {
        dred_mode();
        println!("final reason=n/a");
        return;
    }
    if arg == "warp1" {
        warp_probe();
        println!("final reason=n/a");
        return;
    }
    if arg == "dred2" {
        dred2();
        return;
    }
    let dev = device();
    match arg.as_str() {
        "a" => cand_a(dev),
        "b" => cand_b(dev),
        "c" => cand_c(dev),
        "d" => cand_d(dev),
        "nullsrv" => cand_nullsrv(dev),
        "cast" => cand_cast(dev),
        "null1" => {
            let fmt: u32 = std::env::args().nth(2).and_then(|s| s.parse().ok()).unwrap_or(120);
            let dim: u32 = std::env::args().nth(3).and_then(|s| s.parse().ok()).unwrap_or(4);
            null1(dev, fmt, dim);
        }
        "cast2" => {
            let rf: u32 = std::env::args().nth(2).and_then(|s| s.parse().ok()).unwrap_or(42);
            let sf: u32 = std::env::args().nth(3).and_then(|s| s.parse().ok()).unwrap_or(67);
            cast2(dev, rf, sf);
        }
        "srvbuf" => srvbuf(dev),
        "dsv1" => {
            let rf: u32 = std::env::args().nth(2).and_then(|s| s.parse().ok()).unwrap_or(40);
            let vf: u32 = std::env::args().nth(3).and_then(|s| s.parse().ok()).unwrap_or(40);
            dsv1(dev, rf, vf);
        }
        "align2" => {
            let off: u64 = std::env::args().nth(2).and_then(|s| s.parse::<u64>().ok()).unwrap_or(0);
            let lay: u32 = std::env::args().nth(3).and_then(|s| s.parse().ok()).unwrap_or(0);
            let fmt: u32 = std::env::args().nth(4).and_then(|s| s.parse().ok()).unwrap_or(28);
            let fl: u32 = std::env::args().nth(5).and_then(|s| s.parse::<u32>().ok()).unwrap_or(1);
            align2(dev, off, lay, fmt, fl);
        }
        "align1" => {
            let off: u64 = std::env::args().nth(2).and_then(|s| s.parse::<u64>().ok()).unwrap_or(0);
            let lay: u32 = std::env::args().nth(3).and_then(|s| s.parse().ok()).unwrap_or(0);
            align1(dev, off, lay);
        }
        "defer1" => defer1(dev),
        "defer2" => defer2(dev),
        "defer3" => defer3(dev),
        "defer4" => defer4(dev),
        "defer5" => defer5(dev),
        "defer6" => defer6(dev),
        "defer7" => defer7(dev),
        "defer8" => defer8(dev),
        "defer9" => defer9(dev),
        "defer10" => defer10(dev),
        "defer13" => defer13(dev),
        "defer12" => defer12(dev),
        "defer11" => defer11(dev),
        "infoq" => infoq_mode(dev),
        "cbv" => cbvtest(dev),
        "rtv" => rtvtest(dev),
        _ => heapstart(dev),
    }
    println!("final reason={:#x}", reason(dev));
}
