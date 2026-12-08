#pragma once

// beacon_fix_log — records where the radar was standing the moment a
// tracked BLE beacon was lost (RSSI timeout in beacon_proximity.cpp), so
// you have something to navigate back to if a tag drops out of range
// unexpectedly. Geocaching-motivated: lose a cache container or a tracked
// item's signal, and "where was I 30 seconds ago" is exactly the thing
// that's otherwise gone the moment the radar screen stops updating.
//
// Deliberately NOT built on field_log.cpp's ring-buffer/writer-task
// machinery: that system exists specifically to let a 100Hz continuous
// sampling task avoid blocking on SD I/O, for a fixed vocabulary of
// compass-calibration sample labels. A beacon loss is a rare, one-off
// event (at most a handful per outing), so a direct, synchronous file
// append from the caller's own task is a bounded, acceptable cost here —
// reusing field_log's apparatus for this would be solving a problem this
// feature doesn't have while adding a label/shape mismatch it doesn't fit.
//
// Writes into the same /sdcard/logs directory field_log.cpp and
// gpx_server.cpp's web /logs routes already use — gpx_server.cpp's
// logs_list_handler lists any .csv/.log file in that folder already, so
// this file shows up and is downloadable there with no new web route, and
// inherits the same dev-mode visibility gate and HTTP admin
// authentication those routes already have (see gpx_server.cpp).

#include <stdint.h>

namespace beacon_fix_log {

// Appends one CSV row recording a beacon-loss event. Call once per
// OUT_OF_RANGE transition (not on every tick while already lost) — see the
// call site in beacon_proximity.cpp.
//
// Safe to call unconditionally: does nothing (no-op, no error) if there's
// no SD card mounted. gps_valid=false (no fix, or none ever acquired) is
// recorded honestly as an empty position rather than writing out
// whatever lat/lon happen to be sitting in a zero-initialized GPSData
// struct — 0,0 is a real place (the South Atlantic), not a safe stand-in
// for "unknown".
void logLoss(double lat, double lon, bool gps_valid, int sats, float hdop,
             bool has_utc_time, int year, int month, int day, int hour, int minute, int second,
             float last_rssi_dbm, float last_distance_m);

} // namespace beacon_fix_log
