
use core::ffi::c_void;

#[link(name = "kernel32")]
unsafe extern "system" {
    fn DefineDosDeviceW(flags: u32, name: *const u16, target: *const u16) -> i32;
    fn QueryDosDeviceW(name: *const u16, target: *mut u16, max: u32) -> u32;
    fn GetModuleFileNameW(module: *mut c_void, out: *mut u16, size: u32) -> u32;
    fn GetLastError() -> u32;
}

fn wide(s: &str) -> Vec<u16> {
    s.encode_utf16().chain(Some(0)).collect()
}

fn image_dir() -> Option<String> {
    let mut buf = [0u16; 1024];
    let n = unsafe { GetModuleFileNameW(core::ptr::null_mut(), buf.as_mut_ptr(), buf.len() as u32) };
    if n == 0 || n as usize >= buf.len() {
        return None;
    }
    let s = String::from_utf16_lossy(&buf[..n as usize]);
    let cut = s.rfind(['\\', '/'])?;
    Some(s[..cut].to_string())
}

pub fn map_for_this_process(letter: &str) -> String {
    if letter.is_empty() {
        return "drive map: disabled".to_string();
    }
    let Some(dir) = image_dir() else {
        return "drive map: cannot resolve the image directory; skipped".to_string();
    };
    map_dir_for_this_process(letter, &dir)
}

pub fn map_dir_for_this_process(letter: &str, dir: &str) -> String {
    if letter.is_empty() || dir.is_empty() {
        return "drive map: disabled".to_string();
    }

    let dir = dir.replace('/', "\\");
    let dir = dir.as_str();
    let name = wide(letter);

    let nt_target = wide(&format!("\\??\\{}", dir.trim_end_matches(['\\', '/'])));
    let ok = unsafe { DefineDosDeviceW(0, name.as_ptr(), nt_target.as_ptr()) } != 0;
    let err = if ok { 0 } else { unsafe { GetLastError() } };

    let mut back = [0u16; 1024];
    let n = unsafe { QueryDosDeviceW(name.as_ptr(), back.as_mut_ptr(), back.len() as u32) } as usize;
    let resolved = if n == 0 {
        format!("<unresolved err {}>", unsafe { GetLastError() })
    } else {

        let end = back[..n.min(back.len())].iter().position(|&c| c == 0).unwrap_or(n);
        String::from_utf16_lossy(&back[..end])
    };

    format!(
        "drive map: {letter} -> {dir} define_ok={ok} err={err} resolved=\"{resolved}\""
    )
}
