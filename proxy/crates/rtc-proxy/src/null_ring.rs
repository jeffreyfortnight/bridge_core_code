// P-0028: ring buffer of the last create/query calls that returned NULL or a
// failure HRESULT. On a small-address write AV, dump_last() names the call the
// title trusted and then wrote through. Default-on (cheap: only records anomalies).
#![allow(unsafe_op_in_unsafe_fn)]

use std::collections::VecDeque;
use std::sync::Mutex;

static RING: Mutex<VecDeque<(u32, i32, usize)>> = Mutex::new(VecDeque::new());

/// Record a create/query result. Keeps only failures (hr < 0) or NULL out-params.
pub fn note(slot: u32, hr: i32, out: usize) {
    if hr < 0 || out == 0 {
        let mut q = RING.lock().unwrap();
        if q.len() >= 64 {
            q.pop_front();
        }
        q.push_back((slot, hr, out));
    }
}

/// Log the last up-to-16 recorded anomalies, newest first.
pub fn dump_last(tag: &str) {
    let q = RING.lock().unwrap();
    for (s, hr, out) in q.iter().rev().take(16) {
        crate::devwrap::log(&format!("NULLRING {tag} slot={s:#x} hr={hr:#x} out={out:#x}"));
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn only_failures_are_kept() {
        note(0xAA, 0, 0x1000); // success, non-null -> ignored
        note(0xBB, -1, 0); // failure -> kept
        let q = RING.lock().unwrap();
        assert_eq!(q.back().map(|e| e.0), Some(0xBB));
    }
}