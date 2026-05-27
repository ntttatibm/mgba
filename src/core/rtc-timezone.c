/* Copyright (c) 2013-2026 Jeffrey Pfau
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */
#include <mgba/core/interface.h>

#include <mgba/core/core.h>
#include <mgba-util/configuration.h>

#include <time.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/time.h>
#endif

struct mRTCTimezoneSource {
	struct mRTCSource d;
	int32_t timezoneOffset; // Offset in seconds from UTC
	bool useSystemTimezone;
};

static time_t _rtcTimezoneCallback(struct mRTCSource* source);
static void _rtcTimezoneSample(struct mRTCSource* source);

void mRTCTimezoneSourceInit(struct mRTCTimezoneSource* rtc) {
	rtc->d.sample = _rtcTimezoneSample;
	rtc->d.unixTime = _rtcTimezoneCallback;
	rtc->d.serialize = NULL;
	rtc->d.deserialize = NULL;
	rtc->timezoneOffset = 0;
	rtc->useSystemTimezone = true;
}

void mRTCTimezoneSourceSetOffset(struct mRTCTimezoneSource* rtc, int32_t offsetSeconds) {
	rtc->timezoneOffset = offsetSeconds;
	rtc->useSystemTimezone = false;
}

void mRTCTimezoneSourceSetTimezone(struct mRTCTimezoneSource* rtc, const char* timezone) {
	if (!timezone || strlen(timezone) == 0) {
		rtc->useSystemTimezone = true;
		rtc->timezoneOffset = 0;
		return;
	}

	// Parse timezone string (e.g., "UTC+7", "Asia/Saigon", "+0700")
	// Simple implementation: parse offset format like "+07:00" or "+0700"
	if (timezone[0] == '+' || timezone[0] == '-') {
		int sign = (timezone[0] == '+') ? 1 : -1;
		int hours = 0, minutes = 0;
		
		// Try format: +HH:MM or +HHMM
		if (strchr(timezone, ':')) {
			sscanf(timezone + 1, "%d:%d", &hours, &minutes);
		} else {
			sscanf(timezone + 1, "%2d%2d", &hours, &minutes);
		}
		
		rtc->timezoneOffset = sign * (hours * 3600 + minutes * 60);
		rtc->useSystemTimezone = false;
	} else {
		// For named timezones, try to use system timezone database
		// This is a simplified implementation
		// In a full implementation, you would parse /usr/share/zoneinfo
		
		// Common timezone mappings
		struct {
			const char* name;
			int32_t offset;
		} commonTimezones[] = {
			{"UTC", 0},
			{"GMT", 0},
			{"EST", -5 * 3600},
			{"CST", -6 * 3600},
			{"MST", -7 * 3600},
			{"PST", -8 * 3600},
			{"JST", 9 * 3600},
			{"Asia/Tokyo", 9 * 3600},
			{"Asia/Saigon", 7 * 3600},
			{"Asia/Ho_Chi_Minh", 7 * 3600},
			{"Asia/Bangkok", 7 * 3600},
			{"Asia/Shanghai", 8 * 3600},
			{"Europe/London", 0},
			{"Europe/Paris", 1 * 3600},
			{"America/New_York", -5 * 3600},
			{"America/Los_Angeles", -8 * 3600},
			{NULL, 0}
		};
		
		for (int i = 0; commonTimezones[i].name; i++) {
			if (strcmp(timezone, commonTimezones[i].name) == 0) {
				rtc->timezoneOffset = commonTimezones[i].offset;
				rtc->useSystemTimezone = false;
				return;
			}
		}
		
		// If not found, fall back to system timezone
		rtc->useSystemTimezone = true;
		rtc->timezoneOffset = 0;
	}
}

static int32_t _getSystemTimezoneOffset(void) {
#ifdef _WIN32
	TIME_ZONE_INFORMATION tzInfo;
	DWORD result = GetTimeZoneInformation(&tzInfo);
	if (result == TIME_ZONE_ID_INVALID) {
		return 0;
	}
	// Windows bias is in minutes, negative for east of UTC
	return -(tzInfo.Bias * 60);
#else
	// On POSIX systems, use localtime to get timezone offset
	time_t now = time(NULL);
	struct tm local_tm;
	struct tm utc_tm;
	
	localtime_r(&now, &local_tm);
	gmtime_r(&now, &utc_tm);
	
	// Calculate offset in seconds
	time_t local_time = mktime(&local_tm);
	time_t utc_time = mktime(&utc_tm);
	
	// The difference gives us the offset
	// Note: tm_gmtoff is available on some systems
#ifdef HAVE_TM_GMTOFF
	return local_tm.tm_gmtoff;
#else
	// Fallback calculation
	return (int32_t)difftime(local_time, utc_time);
#endif
#endif
}

static void _rtcTimezoneSample(struct mRTCSource* source) {
	// Update timezone offset if using system timezone
	struct mRTCTimezoneSource* rtc = (struct mRTCTimezoneSource*) source;
	if (rtc->useSystemTimezone) {
		rtc->timezoneOffset = _getSystemTimezoneOffset();
	}
}

static time_t _rtcTimezoneCallback(struct mRTCSource* source) {
	struct mRTCTimezoneSource* rtc = (struct mRTCTimezoneSource*) source;
	
	// Get current UTC time
	time_t utc_time = time(NULL);
	
	// Apply timezone offset
	if (rtc->useSystemTimezone) {
		// Update offset in case DST changed
		rtc->timezoneOffset = _getSystemTimezoneOffset();
	}
	
	// Return time adjusted for timezone
	// Note: We return UTC time + offset for the RTC to use
	// The actual game will interpret this as local time
	return utc_time + rtc->timezoneOffset;
}

// Helper function to initialize RTC from configuration
void mRTCTimezoneSourceInitFromConfig(struct mRTCTimezoneSource* rtc, const struct Configuration* config) {
	mRTCTimezoneSourceInit(rtc);
	
	if (!config) {
		return;
	}
	
	// Check for timezone configuration
	const char* timezone = ConfigurationGetValue(config, "rtc", "timezone");
	if (timezone) {
		mRTCTimezoneSourceSetTimezone(rtc, timezone);
	} else {
		// Check for offset configuration
		const char* offsetStr = ConfigurationGetValue(config, "rtc", "timezoneOffset");
		if (offsetStr) {
			int32_t offset = atoi(offsetStr);
			mRTCTimezoneSourceSetOffset(rtc, offset);
		}
	}
}

// Made with Bob
