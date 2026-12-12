use std::{fs,path::Path};
pub fn capacity() -> Result<u64, String> {
    let info = fs::read_to_string("/proc/meminfo")
        .map_err(|e| e.to_string())?;

    let mut ram = info
        .lines()
        .find_map(|l| {
            l.strip_prefix("MemAvailable:")?
                .split_whitespace()
                .next()?
                .parse::<u64>()
                .ok()
        })
        .ok_or("MemAvailable missing")?
        .checked_mul(1024)
        .ok_or("overflow")?;

    // Virtual memory the kernel can really give this run: free swap is observed too.
    let swap = info
        .lines()
        .find_map(|l| {
            l.strip_prefix("SwapFree:")?
                .split_whitespace()
                .next()?
                .parse::<u64>()
                .ok()
        })
        .unwrap_or(0)
        .checked_mul(1024)
        .ok_or("overflow")?;
    ram = ram.checked_add(swap).ok_or("overflow")?;

    let cg = fs::read_to_string("/proc/self/cgroup")
        .map_err(|e| e.to_string())?;

    let rel = cg
        .lines()
        .find_map(|l| l.strip_prefix("0::/"))
        .ok_or("cgroup v2 required")?;

    let root = Path::new("/sys/fs/cgroup");
    let mut dir = root.join(rel);

    loop {
        let max = dir.join("memory.max");

        if max.exists() {
            let m = fs::read_to_string(max)
                .map_err(|e| e.to_string())?;

            let current = fs::read_to_string(
                dir.join("memory.current")
            )
            .map_err(|e| e.to_string())?
            .trim()
            .parse::<u64>()
            .map_err(|e| e.to_string())?;

            println!(
                "CGROUP path={} max={} current={}",
                dir.display(),
                m.trim(),
                current
            );

            if m.trim() != "max" {
                ram = ram.min(
                    m.trim()
                        .parse::<u64>()
                        .map_err(|e| e.to_string())?
                        .saturating_sub(current)
                );
            }
        } else if dir != root {
            return Err(
                "cgroup memory observation unavailable".into()
            );
        }

        if dir == root {
            break;
        }

        if !dir.pop() {
            return Err("invalid cgroup path".into());
        }
    }

    Ok(ram)
}


/// Resident memory of this very process (the administrator), observed, not assumed.
pub fn own_resident() -> Result<u128, String> {
    let s = fs::read_to_string("/proc/self/status").map_err(|e| e.to_string())?;
    let kib: u128 = s
        .lines()
        .find_map(|l| l.strip_prefix("VmRSS:")?.split_whitespace().next()?.parse().ok())
        .ok_or("VmRSS missing")?;
    kib.checked_mul(1024).ok_or_else(|| "overflow".into())
}
