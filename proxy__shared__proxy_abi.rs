
use core::sync::atomic::{AtomicU32, AtomicU64, AtomicUsize};

pub const ABI_VERSION: u32 = 1;

pub const SAMPLES: usize = 64;

pub const KIND_TYPED: u32 = 0;
pub const KIND_STUB: u32 = 1;
pub const KIND_FORWARD: u32 = 2;

pub const RET_CONST: u32 = 0;
pub const RET_ARG0: u32 = 1;

#[repr(C)]
pub struct Sample {

    pub args: [AtomicU64; 4],

    pub caller_rva: AtomicU64,

    pub ret: AtomicU64,
}

impl Sample {
    pub const fn new() -> Sample {
        Sample {
            args: [const { AtomicU64::new(0) }; 4],
            caller_rva: AtomicU64::new(0),
            ret: AtomicU64::new(0),
        }
    }
}

#[repr(C)]
pub struct Slot {

    pub name: *const u8,

    pub fwd: *const u8,
    pub kind: u32,
    pub default_ret_kind: u32,
    pub default_ret_val: u64,

    pub ret_ready: AtomicU32,
    pub ret_kind: AtomicU32,
    pub ret_val: AtomicU64,
    pub fwd_fn: AtomicUsize,

    pub fwd_hits: AtomicU64,
    pub calls: AtomicU64,
    pub samples: [Sample; SAMPLES],
}

unsafe impl Sync for Slot {}

impl Slot {
    pub const fn new(
        name: &'static [u8],
        fwd: &'static [u8],
        kind: u32,
        default_ret_kind: u32,
        default_ret_val: u64,
    ) -> Slot {
        Slot {
            name: name.as_ptr(),
            fwd: fwd.as_ptr(),
            kind,
            default_ret_kind,
            default_ret_val,
            ret_ready: AtomicU32::new(0),
            ret_kind: AtomicU32::new(0),
            ret_val: AtomicU64::new(0),
            fwd_fn: AtomicUsize::new(0),
            fwd_hits: AtomicU64::new(0),
            calls: AtomicU64::new(0),
            samples: [const { Sample::new() }; SAMPLES],
        }
    }
}

#[repr(C)]
pub struct Info {
    pub abi: u32,
    pub n: u32,

    pub module: *const u8,
    pub slots: *const Slot,
}

unsafe impl Sync for Info {}
