# RTC Timezone Support Guide

## Overview

mGBA now includes timezone-aware Real-Time Clock (RTC) support, allowing games with RTC functionality (like Pokémon Gold/Silver/Crystal) to display the correct local time based on your timezone configuration.

## Features

- **Automatic System Timezone Detection**: By default, mGBA automatically detects and uses your system's timezone
- **Manual Timezone Configuration**: Set a specific timezone or offset
- **Multiple Configuration Methods**: Configure via config file, command line, or programmatically
- **Cross-Platform Support**: Works on Windows, Linux, macOS, and other POSIX systems

## Supported Games

Games that use RTC functionality:
- **Game Boy**: Pokémon Gold, Silver, Crystal
- **Game Boy Advance**: Pokémon Ruby, Sapphire, Emerald
- **Game Boy Advance**: Boktai series (solar sensor games)
- Other games with MBC3 RTC or similar hardware

## Configuration

### Method 1: Configuration File

Edit your mGBA configuration file (usually `~/.config/mgba/config.ini` on Linux or `%APPDATA%\mgba\config.ini` on Windows):

```ini
[rtc]
# Use a named timezone
timezone=Asia/Saigon

# OR use an offset in seconds (25200 = UTC+7)
# timezoneOffset=25200

# OR use an offset string
# timezone=+07:00
```

### Method 2: Supported Timezone Formats

#### Named Timezones
```
UTC
GMT
Asia/Tokyo          (UTC+9)
Asia/Saigon         (UTC+7)
Asia/Ho_Chi_Minh    (UTC+7)
Asia/Bangkok        (UTC+7)
Asia/Shanghai       (UTC+8)
Europe/London       (UTC+0)
Europe/Paris        (UTC+1)
America/New_York    (UTC-5)
America/Los_Angeles (UTC-8)
EST                 (UTC-5)
PST                 (UTC-8)
JST                 (UTC+9)
```

#### Offset Strings
```
+07:00   (7 hours ahead of UTC)
+0700    (same as above)
-05:00   (5 hours behind UTC)
-0500    (same as above)
```

#### Offset in Seconds
```
25200    (UTC+7: 7 * 3600 seconds)
-18000   (UTC-5: -5 * 3600 seconds)
```

## Usage Examples

### Example 1: Vietnam/Thailand/Indonesia (UTC+7)
```ini
[rtc]
timezone=Asia/Saigon
```
or
```ini
[rtc]
timezone=+07:00
```

### Example 2: Japan (UTC+9)
```ini
[rtc]
timezone=Asia/Tokyo
```

### Example 3: US Eastern Time (UTC-5)
```ini
[rtc]
timezone=America/New_York
```

### Example 4: Use System Timezone (Default)
```ini
[rtc]
# Leave empty or omit the section entirely
# mGBA will automatically use your system timezone
```

## Programming Interface

### C API Usage

```c
#include <mgba/core/rtc-timezone.h>

// Initialize with system timezone (default)
struct mRTCTimezoneSource rtc;
mRTCTimezoneSourceInit(&rtc);

// Set specific timezone
mRTCTimezoneSourceSetTimezone(&rtc, "Asia/Saigon");

// Set offset in seconds (UTC+7)
mRTCTimezoneSourceSetOffset(&rtc, 25200);

// Initialize from configuration
struct Configuration config;
mRTCTimezoneSourceInitFromConfig(&rtc, &config);

// Use with core
mCoreSetRTC(core, &rtc.d);
```

## How It Works

1. **System Timezone Detection**: 
   - On Windows: Uses `GetTimeZoneInformation()` API
   - On POSIX systems: Uses `localtime_r()` and `gmtime_r()` to calculate offset
   - Automatically handles Daylight Saving Time (DST)

2. **Time Calculation**:
   - Gets current UTC time using `time(NULL)`
   - Applies timezone offset
   - Returns adjusted time to the game

3. **Configuration Priority**:
   - Manual timezone setting (highest priority)
   - Manual offset setting
   - System timezone (default, lowest priority)

## Troubleshooting

### Game shows wrong time
1. Check your system timezone is set correctly
2. Verify the timezone configuration in mGBA config file
3. Try using an explicit offset instead of named timezone

### Time doesn't update
1. Restart mGBA after changing configuration
2. Check that the game actually uses RTC (not all games do)
3. Verify the save file has RTC data

### DST (Daylight Saving Time) issues
- When using system timezone, DST is handled automatically
- When using manual offset, you need to adjust the offset manually for DST

## Technical Details

### Timezone Offset Calculation

The timezone offset is calculated as:
```
local_time = utc_time + timezone_offset
```

Where:
- `utc_time`: Current time in UTC (from `time(NULL)`)
- `timezone_offset`: Offset in seconds from UTC
- `local_time`: Time adjusted for timezone

### Supported Platforms

- **Windows**: Full support using Windows Time Zone API
- **Linux**: Full support using POSIX time functions
- **macOS**: Full support using POSIX time functions
- **BSD**: Full support using POSIX time functions
- **Other POSIX**: Basic support (may not handle DST automatically)

## Migration from Old RTC

If you're upgrading from an older version of mGBA:

1. Your existing saves will continue to work
2. The RTC will automatically use your system timezone
3. No configuration changes are required unless you want to use a different timezone

## Contributing

To add support for more named timezones, edit the `commonTimezones` array in `mgba/src/core/rtc-timezone.c`.

## See Also

- [mGBA Configuration Guide](https://mgba.io/docs/config.html)
- [RTC Implementation Details](mgba/src/core/rtc-timezone.c)
- [Bug Report](mgba/BUG_REPORT_AND_FIXES.md)