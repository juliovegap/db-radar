#include "utils/beacon_fix_log.h"

#include <stdio.h>
#include <sys/stat.h>

namespace beacon_fix_log {

namespace {

// Same directory field_log.cpp and gpx_server.cpp's /logs routes already
// use — see this module's header comment for why that's deliberate.
constexpr const char* LOGS_DIR = "/sdcard/logs";
constexpr const char* FILE_PATH = "/sdcard/logs/beacon_last_fix.csv";

bool ensureLogsDir() {
    struct stat st;
    if (stat(LOGS_DIR, &st) == 0) return true;
    return mkdir(LOGS_DIR, 0777) == 0;
}

} // namespace

void logLoss(double lat, double lon, bool gps_valid, int sats, float hdop,
             bool has_utc_time, int year, int month, int day, int hour, int minute, int second,
             float last_rssi_dbm, float last_distance_m) {
    if (!ensureLogsDir()) return;  // no SD card mounted — silently skip, see header comment

    // Append mode creates the file on first call; ftell() right after fopen
    // tells us whether it was empty (either brand new, or a prior run's
    // call that got truncated to nothing) so the header gets written
    // exactly once, not duplicated on every subsequent beacon loss.
    FILE* f = fopen(FILE_PATH, "a");
    if (!f) return;

    if (ftell(f) == 0) {
        fprintf(f, "timestamp_utc,lat,lon,gps_valid,sats,hdop,last_rssi_dbm,last_distance_m\n");
    }

    char ts[24] = "";
    if (has_utc_time) {
        snprintf(ts, sizeof(ts), "%04d-%02d-%02dT%02d:%02d:%02dZ",
                  year, month, day, hour, minute, second);
    }
    // ts stays empty when has_utc_time is false — an empty CSV field is a
    // clearer "we don't know" than fabricating a device-uptime-derived
    // guess at wall-clock time.

    // lat/lon are written only alongside a genuine fix; see this module's
    // header comment for why a struct-default 0,0 is not an acceptable
    // stand-in for "no fix" here.
    if (gps_valid) {
        fprintf(f, "%s,%.6f,%.6f,1,%d,%.1f,%.1f,%.1f\n",
                 ts, lat, lon, sats, (double)hdop, (double)last_rssi_dbm, (double)last_distance_m);
    } else {
        fprintf(f, "%s,,,0,%d,%.1f,%.1f,%.1f\n",
                 ts, sats, (double)hdop, (double)last_rssi_dbm, (double)last_distance_m);
    }

    fclose(f);
}

} // namespace beacon_fix_log
