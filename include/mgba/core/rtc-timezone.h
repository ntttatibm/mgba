/* Copyright (c) 2013-2026 Jeffrey Pfau
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */
#ifndef M_RTC_TIMEZONE_H
#define M_RTC_TIMEZONE_H

#include <mgba-util/common.h>

CXX_GUARD_START

#include <mgba/core/interface.h>

struct Configuration;

/**
 * Timezone-aware RTC source
 * 
 * This RTC source supports timezone configuration, allowing games to display
 * the correct local time based on the user's timezone setting.
 * 
 * Features:
 * - Automatic system timezone detection (default)
 * - Manual timezone offset configuration (in seconds)
 * - Named timezone support (e.g., "Asia/Saigon", "America/New_York")
 * - Offset string parsing (e.g., "+07:00", "+0700")
 * - Configuration file integration
 */
struct mRTCTimezoneSource {
	struct mRTCSource d;
	int32_t timezoneOffset;  // Offset in seconds from UTC
	bool useSystemTimezone;  // If true, automatically detect system timezone
};

/**
 * Initialize a timezone-aware RTC source
 * 
 * By default, uses the system timezone.
 * 
 * @param rtc The RTC source to initialize
 */
void mRTCTimezoneSourceInit(struct mRTCTimezoneSource* rtc);

/**
 * Set a manual timezone offset
 * 
 * @param rtc The RTC source
 * @param offsetSeconds Offset from UTC in seconds (e.g., 25200 for UTC+7)
 */
void mRTCTimezoneSourceSetOffset(struct mRTCTimezoneSource* rtc, int32_t offsetSeconds);

/**
 * Set timezone by name or offset string
 * 
 * Supported formats:
 * - Offset strings: "+07:00", "+0700", "-05:00", "-0500"
 * - Named timezones: "UTC", "Asia/Saigon", "America/New_York", etc.
 * - Empty string or NULL: Use system timezone
 * 
 * @param rtc The RTC source
 * @param timezone Timezone string
 */
void mRTCTimezoneSourceSetTimezone(struct mRTCTimezoneSource* rtc, const char* timezone);

/**
 * Initialize RTC from configuration file
 * 
 * Reads timezone settings from the configuration:
 * - [rtc] timezone = "Asia/Saigon"  (named timezone)
 * - [rtc] timezoneOffset = 25200    (offset in seconds)
 * 
 * @param rtc The RTC source
 * @param config Configuration object
 */
void mRTCTimezoneSourceInitFromConfig(struct mRTCTimezoneSource* rtc, const struct Configuration* config);

CXX_GUARD_END

#endif

// Made with Bob
