
#![allow(non_snake_case, dead_code)]

use crate::config::Config;
use std::ffi::c_void;
use std::io::Write;
use std::sync::atomic::Ordering::Relaxed;

#[path = "../../shared/proxy_abi.rs"]
mod abi;

#[link(name = "kernel32")]
extern "system" {
    fn GetModuleHandleW(name: *const u16) -> *mut c_void;
    fn GetProcAddress(m: *mut c_void, name: *const u8) -> *const c_void;
}

struct Mod {
    alias: String,
    dll: String,
    wide: Vec<u16>,
    info: *const abi::Info,
    announced: bool,
    bad_abi: bool,
    missing_reported: bool,
    seen: Vec<bool>,
    prev: Vec<u64>,
}

pub struct Bridge {
    mods: Vec<Mod>,
}

unsafe impl Send for Bridge {}

fn cstr(p: *const u8) -> String {
    if p.is_null() {
        return String::new();
    }
    let mut n = 0usize;
    unsafe {
        while *p.add(n) != 0 {
            n += 1;
        }
        String::from_utf8_lossy(std::slice::from_raw_parts(p, n)).into_owned()
    }
}

fn kind_name(k: u32) -> &'static str {
    match k {
        abi::KIND_TYPED => "typed",
        abi::KIND_STUB => "stub",
        abi::KIND_FORWARD => "forward",
        _ => "?",
    }
}

impl Bridge {

    pub fn from_cfg(cfg: &Config) -> Option<Bridge> {
        let list = cfg.get("proxy", "modules")?;
        let mut mods = Vec::new();
        for alias in list.split(',').map(str::trim).filter(|s| !s.is_empty()) {
            let dll = cfg.get("proxy", alias).map(str::to_string).unwrap_or_else(|| format!("{alias}.dll"));
            let wide: Vec<u16> = dll.encode_utf16().chain(Some(0)).collect();
            mods.push(Mod {
                alias: alias.to_string(),
                dll,
                wide,
                info: std::ptr::null(),
                announced: false,
                bad_abi: false,
                missing_reported: false,
                seen: Vec::new(),
                prev: Vec::new(),
            });
        }
        if mods.is_empty() {
            None
        } else {
            Some(Bridge { mods })
        }
    }

    pub fn tick<W: Write>(&mut self, w: &mut W, t: f64) {
        for m in self.mods.iter_mut() {
            let ip = unsafe { resolve(m) };
            let Some(ip) = ip else {
                if !m.missing_reported && t > 2.0 {
                    m.missing_reported = true;
                    let _ = writeln!(w, "PMISS module={} dll={}", m.alias, m.dll);
                }
                continue;
            };
            let info = unsafe { &*ip };
            if info.abi != abi::ABI_VERSION {
                if !m.bad_abi {
                    m.bad_abi = true;
                    let _ = writeln!(w, "PERR module={} abi={} expected={}", m.alias, info.abi, abi::ABI_VERSION);
                }
                continue;
            }
            let n = info.n as usize;
            if !m.announced {
                m.announced = true;
                m.seen = vec![false; n];
                m.prev = vec![0; n];
                let _ = writeln!(w, "PROXY module={} dll={} abi={} n={}", m.alias, m.dll, info.abi, n);
            }
            let mut s = String::new();
            for i in 0..n.min(m.seen.len()) {
                let slot = unsafe { &*info.slots.add(i) };
                let calls = slot.calls.load(Relaxed);
                if calls > m.prev[i] {
                    s.push_str(&format!("{}:{},", cstr(slot.name), calls - m.prev[i]));
                    m.prev[i] = calls;
                }
                if calls > 0 && !m.seen[i] {
                    m.seen[i] = true;
                    let sm = &slot.samples[0];

                    let _ = writeln!(
                        w,
                        "PFIRST module={} symbol={} kind={} fwd_hits={} caller_rva=0x{:x} ret=0x{:x} a=0x{:x},0x{:x},0x{:x},0x{:x}",
                        m.alias,
                        cstr(slot.name),
                        kind_name(slot.kind),
                        slot.fwd_hits.load(Relaxed),
                        sm.caller_rva.load(Relaxed),
                        sm.ret.load(Relaxed),
                        sm.args[0].load(Relaxed),
                        sm.args[1].load(Relaxed),
                        sm.args[2].load(Relaxed),
                        sm.args[3].load(Relaxed),
                    );
                }
            }
            if !s.is_empty() {
                let _ = writeln!(w, "PT t={t:.3} module={} calls={s}", m.alias);
            }
        }
    }

    pub fn dump_args<W: Write>(&mut self, w: &mut W) {
        for m in self.mods.iter_mut() {
            let Some(ip) = (unsafe { resolve(m) }) else { continue };
            let info = unsafe { &*ip };
            if info.abi != abi::ABI_VERSION {
                continue;
            }
            for i in 0..info.n as usize {
                let slot = unsafe { &*info.slots.add(i) };
                let calls = slot.calls.load(Relaxed);
                let k = (calls as usize).min(abi::SAMPLES);
                for j in 0..k {
                    let sm = &slot.samples[j];
                    let _ = writeln!(
                        w,
                        "PARGS module={} symbol={} calls={} n={} a=0x{:x},0x{:x},0x{:x},0x{:x} caller_rva=0x{:x} ret=0x{:x}",
                        m.alias,
                        cstr(slot.name),
                        calls,
                        j,
                        sm.args[0].load(Relaxed),
                        sm.args[1].load(Relaxed),
                        sm.args[2].load(Relaxed),
                        sm.args[3].load(Relaxed),
                        sm.caller_rva.load(Relaxed),
                        sm.ret.load(Relaxed),
                    );
                }
            }
        }
    }
}

unsafe fn resolve(m: &mut Mod) -> Option<*const abi::Info> {
    if m.info.is_null() {
        let h = GetModuleHandleW(m.wide.as_ptr());
        if h.is_null() {
            return None;
        }
        let p = GetProcAddress(h, b"rtc_proxy_info\0".as_ptr());
        if p.is_null() {
            return None;
        }
        let f: extern "C" fn() -> *const abi::Info = std::mem::transmute(p);
        m.info = f();
    }
    if m.info.is_null() {
        None
    } else {
        Some(m.info)
    }
}
