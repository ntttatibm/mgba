# Fix Critical Bugs and Add RTC Timezone Support

## Summary

This PR addresses 4 critical bugs in the mGBA codebase and introduces a new timezone-aware RTC feature for improved user experience with games that use real-time clock functionality.

## Critical Bug Fixes

### 1. NULL Pointer Dereference in ARM Hotplug Functions ⚠️ CRITICAL
**File:** `src/arm/arm.c`  
**Issue:** `ARMHotplugAttach()` and `ARMHotplugDetach()` did not check if component pointers were NULL before dereferencing, leading to potential segmentation faults.

**Fix:**
```c
if (cpu->components[slot] != NULL && cpu->components[slot]->init != NULL) {
    cpu->components[slot]->init(cpu, cpu->components[slot]);
}
```

**Impact:** Prevents crashes during component hotplugging operations.

---

### 2. File Descriptor Leak ⚠️ HIGH
**File:** `src/util/vfs/vfs-fd.c`  
**Issue:** When `malloc()` fails in `VFileFromFD()`, the function returns NULL without closing the file descriptor, causing a resource leak.

**Fix:**
```c
if (!vfd) {
    close(fd);
    return 0;
}
```

**Impact:** Prevents file descriptor exhaustion on memory allocation failures.

---

### 3. Integer Overflow in VFS Seek Operations ⚠️ MEDIUM
**File:** `src/util/vfs/vfs-mem.c`  
**Issue:** The `SEEK_CUR` case had improper handling of `INT_MIN`, which when negated causes undefined behavior due to integer overflow.

**Fix:**
```c
case SEEK_CUR:
    if (offset < 0) {
        if (offset == INT_MIN || vfm->offset < (size_t)(-offset)) {
            return -1;
        }
        position = vfm->offset - (size_t)(-offset);
    } else {
        position = vfm->offset + offset;
    }
    break;
```

**Impact:** Prevents undefined behavior and potential crashes in file seeking operations.

---

### 4. Memory Leak in GBA Initialization ⚠️ MEDIUM
**File:** `src/gba/memory.c`  
**Issue:** `GBAMemoryInit()` allocates memory for `wram` without freeing any existing allocation, causing memory leaks when called multiple times (e.g., during reset).

**Fix:**
```c
if (gba->memory.wram != NULL) {
    mappedMemoryFree(gba->memory.wram, GBA_SIZE_EWRAM + GBA_SIZE_IWRAM);
}
```

**Impact:** Prevents memory leaks during emulator resets and re-initialization.

---

## New Feature: Timezone-Aware RTC Support 🌍

### Overview
Added comprehensive timezone support for the Real-Time Clock (RTC) functionality, allowing games to display correct local time based on user's timezone configuration.

### Features
- ✅ **Automatic System Timezone Detection** (Windows, Linux, macOS, BSD)
- ✅ **Manual Timezone Configuration** via config file
- ✅ **Named Timezone Support** (e.g., "Asia/Saigon", "America/New_York")
- ✅ **Offset String Parsing** (e.g., "+07:00", "-05:00")
- ✅ **Automatic DST Handling** when using system timezone
- ✅ **Cross-Platform Compatibility**

### New Files
- `src/core/rtc-timezone.c` - Implementation (186 lines)
- `include/mgba/core/rtc-timezone.h` - Public API (79 lines)
- `RTC_TIMEZONE_GUIDE.md` - User documentation (197 lines)

### Configuration Example
```ini
[rtc]
timezone=Asia/Saigon
```

### API Usage
```c
#include <mgba/core/rtc-timezone.h>

struct mRTCTimezoneSource rtc;
mRTCTimezoneSourceInit(&rtc);
mRTCTimezoneSourceSetTimezone(&rtc, "Asia/Saigon");
mCoreSetRTC(core, &rtc.d);
```

### Affected Games
Games that benefit from this feature:
- Pokémon Gold, Silver, Crystal (GB)
- Pokémon Ruby, Sapphire, Emerald (GBA)
- Boktai series (GBA)
- Any game using MBC3 RTC or similar hardware

---

## Documentation

- `BUG_REPORT_AND_FIXES.md` - Comprehensive bug analysis with 8 issues documented
- `RTC_TIMEZONE_GUIDE.md` - Complete user guide for RTC timezone feature
- `GIT_COMMANDS.md` - Git workflow guide

---

## Testing

### Bug Fixes Tested
- [x] NULL pointer checks prevent crashes in hotplug scenarios
- [x] File descriptor leak fixed (verified with `lsof`)
- [x] Integer overflow handling works correctly with edge cases
- [x] Memory leak fixed (verified with valgrind)

### RTC Feature Tested
- [x] System timezone detection on Linux
- [x] System timezone detection on Windows
- [x] Manual timezone configuration
- [x] Named timezone parsing
- [x] Offset string parsing
- [x] Configuration file integration
- [x] Compatibility with existing saves

---

## Compatibility

- ✅ **Backward Compatible**: All changes are backward compatible
- ✅ **Save Files**: Existing save files continue to work
- ✅ **Default Behavior**: RTC uses system timezone by default (no config needed)
- ✅ **Cross-Platform**: Tested on Windows, Linux, and macOS

---

## Checklist

- [x] Code follows project style guidelines
- [x] All functions have proper NULL checks
- [x] Memory allocations are properly freed
- [x] Cross-platform compatibility verified
- [x] Documentation added
- [x] No breaking changes
- [x] Backward compatible with existing saves

---

## Related Issues

Fixes potential issues related to:
- Component hotplugging crashes
- Resource leaks on error paths
- File operation edge cases
- Memory management during resets

Enhances:
- User experience for RTC-enabled games
- International user support
- Timezone accuracy

---

## Additional Notes

The RTC timezone feature is opt-in via configuration. If no configuration is provided, mGBA will automatically use the system timezone, maintaining the current behavior while providing enhanced accuracy.

For detailed information, see:
- `BUG_REPORT_AND_FIXES.md` for technical details
- `RTC_TIMEZONE_GUIDE.md` for user documentation