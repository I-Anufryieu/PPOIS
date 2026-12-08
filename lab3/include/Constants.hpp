#pragma once

#include <array>

inline constexpr double PI = 3.14159265358979323846;
inline constexpr double DEGREES_IN_CIRCLE = 360.0;
inline constexpr double EARTH_RADIUS_KM = 6371.0;

inline constexpr double MIN_LATITUDE = -90.0;
inline constexpr double MAX_LATITUDE = 90.0;
inline constexpr double MIN_LONGITUDE = -180.0;
inline constexpr double MAX_LONGITUDE = 180.0;
inline constexpr double MIN_ALTITUDE_M = -500.0;
inline constexpr double MAX_ALTITUDE_M = 9000.0;

inline constexpr int MIN_UTC_OFFSET_MINUTES = -12 * 60;
inline constexpr int MAX_UTC_OFFSET_MINUTES = 14 * 60;
inline constexpr int MINUTES_PER_HOUR = 60;
inline constexpr int HOURS_PER_DAY = 24;
inline constexpr int SECONDS_PER_MINUTE = 60;
inline constexpr int SECONDS_PER_HOUR = 3600;

inline constexpr double ABSOLUTE_ZERO_C = -273.15;
inline constexpr double MAX_TEMPERATURE_C = 60.0;
inline constexpr double FREEZING_POINT_C = 0.0;
inline constexpr double KELVIN_OFFSET = 273.15;
inline constexpr double FAHRENHEIT_SCALE = 9.0 / 5.0;
inline constexpr double FAHRENHEIT_OFFSET = 32.0;
inline constexpr double COLD_TEMPERATURE_C = 10.0;
inline constexpr double MILD_TEMPERATURE_C = 20.0;
inline constexpr double WARM_TEMPERATURE_C = 30.0;

inline constexpr double MIN_WIND_SPEED_MPS = 0.0;
inline constexpr double MAX_WIND_SPEED_MPS = 120.0;
inline constexpr double GUST_WIND_SPEED_MPS = 15.0;
inline constexpr double MIN_WIND_DIRECTION_DEGREES = 0.0;
inline constexpr double MAX_WIND_DIRECTION_DEGREES = 360.0;
inline constexpr double MPS_TO_KPH = 3.6;
inline constexpr double WIND_CHILL_MIN_TEMP_C = 10.0;
inline constexpr double WIND_CHILL_MIN_WIND_MPS = 4.8;
inline constexpr double WIND_CHILL_FACTOR = 13.12;
inline constexpr double WIND_CHILL_WIND_FACTOR = 0.6215;
inline constexpr double WIND_CHILL_COEFFICIENT = 11.37;
inline constexpr double WIND_CHILL_TEMP_FACTOR = 0.3965;
inline constexpr double WIND_CHILL_POWER = 0.16;
inline constexpr double COMPASS_SECTOR_DEGREES = 22.5;
inline constexpr int COMPASS_SECTORS = 16;

inline constexpr std::array<double, 12> BEAUFORT_LIMITS_MPS = {
    0.3, 1.6, 3.4, 5.5, 8.0, 10.8, 13.9, 17.2, 20.8, 24.5, 28.5, 32.7
};

inline constexpr double MIN_HUMIDITY_PERCENT = 0.0;
inline constexpr double MAX_HUMIDITY_PERCENT = 100.0;
inline constexpr double COMFORT_HUMIDITY_MIN = 30.0;
inline constexpr double COMFORT_HUMIDITY_MAX = 60.0;
inline constexpr double PERCENT_SCALE = 100.0;
inline constexpr double MAGNUS_A = 17.27;
inline constexpr double MAGNUS_B = 237.7;
inline constexpr double MAGNUS_ABSOLUTE_A = 17.67;
inline constexpr double MAGNUS_ABSOLUTE_B = 243.5;
inline constexpr double SATURATION_PRESSURE_FACTOR = 6.112;
inline constexpr double ABSOLUTE_HUMIDITY_FACTOR = 216.7;

inline constexpr double MIN_PRESSURE_HPA = 800.0;
inline constexpr double MAX_PRESSURE_HPA = 1100.0;
inline constexpr double STANDARD_PRESSURE_HPA = 1013.25;
inline constexpr double STORM_PRESSURE_HPA = 990.0;
inline constexpr double LOW_PRESSURE_HPA = 1000.0;
inline constexpr double NORMAL_PRESSURE_HPA = 1020.0;
inline constexpr double PRESSURE_TREND_THRESHOLD_HPA = 1.0;
inline constexpr double LAPSE_RATE = 0.0065;
inline constexpr double BAROMETRIC_EXPONENT = 5.257;

inline constexpr double MIN_PRECIPITATION_MM = 0.0;
inline constexpr double MAX_PRECIPITATION_MM = 500.0;
inline constexpr double LIGHT_PRECIPITATION_MM = 2.5;
inline constexpr double MODERATE_PRECIPITATION_MM = 10.0;
inline constexpr double HEAVY_PRECIPITATION_MM = 50.0;

inline constexpr double MIN_CLOUD_COVER_PERCENT = 0.0;
inline constexpr double MAX_CLOUD_COVER_PERCENT = 100.0;
inline constexpr double CLEAR_CLOUD_COVER_PERCENT = 12.5;
inline constexpr double FEW_CLOUD_COVER_PERCENT = 37.5;
inline constexpr double SCATTERED_CLOUD_COVER_PERCENT = 62.5;
inline constexpr double BROKEN_CLOUD_COVER_PERCENT = 87.5;
inline constexpr double OKTAS_PER_SKY = 8.0;

inline constexpr double MIN_VISIBILITY_M = 0.0;
inline constexpr double MAX_VISIBILITY_M = 100000.0;
inline constexpr double FOG_VISIBILITY_M = 1000.0;
inline constexpr double POOR_VISIBILITY_M = 4000.0;
inline constexpr double MODERATE_VISIBILITY_M = 10000.0;
inline constexpr double GOOD_VISIBILITY_M = 20000.0;
inline constexpr double METERS_PER_KM = 1000.0;

inline constexpr double MIN_UV_INDEX = 0.0;
inline constexpr double MAX_UV_INDEX = 15.0;
inline constexpr double UV_MODERATE_LIMIT = 3.0;
inline constexpr double UV_HIGH_LIMIT = 6.0;
inline constexpr double UV_VERY_HIGH_LIMIT = 8.0;
inline constexpr double UV_EXTREME_LIMIT = 11.0;

inline constexpr int MIN_AIR_QUALITY_INDEX = 0;
inline constexpr int MAX_AIR_QUALITY_INDEX = 500;
inline constexpr int AQI_GOOD_LIMIT = 50;
inline constexpr int AQI_MODERATE_LIMIT = 100;
inline constexpr int AQI_SENSITIVE_LIMIT = 150;
inline constexpr int AQI_UNHEALTHY_LIMIT = 200;
inline constexpr int AQI_VERY_UNHEALTHY_LIMIT = 300;

inline constexpr double DEFAULT_CALIBRATION_OFFSET = 0.0;
inline constexpr double MAX_CALIBRATION_OFFSET = 5.0;
inline constexpr int MAX_READING_AGE_MINUTES = 60;
inline constexpr double NEARBY_STATION_RADIUS_KM = 50.0;

inline constexpr double MIN_CONFIDENCE_LEVEL = 0.0;
inline constexpr double MAX_CONFIDENCE_LEVEL = 1.0;
inline constexpr double DEFAULT_CONFIDENCE_LEVEL = 0.9;
inline constexpr double DEFAULT_FORECAST_TOLERANCE_C = 2.0;
inline constexpr int FORECAST_POINT_WINDOW_MINUTES = 90;
inline constexpr int MAX_FORECAST_DAYS = 16;

inline constexpr double FORECAST_TREND_THRESHOLD_C = 1.0;
inline constexpr double FORECAST_ACCURACY_EXCELLENT_C = 1.0;
inline constexpr double FORECAST_ACCURACY_GOOD_C = 3.0;
inline constexpr double FORECAST_ACCURACY_FAIR_C = 5.0;
inline constexpr double FORECAST_ACCURACY_SCORE_PER_DEGREE_C = 10.0;
inline constexpr double FORECAST_SCORE_MIN = 0.0;
inline constexpr double FORECAST_SCORE_MAX = 100.0;
inline constexpr double FORECAST_COMPARISON_RADIUS_KM = 50.0;

inline constexpr double MIN_MODEL_RESOLUTION_KM = 0.1;
inline constexpr double MAX_MODEL_RESOLUTION_KM = 100.0;
inline constexpr double MAX_MODEL_EXPECTED_ERROR_C = 20.0;

inline constexpr double SIMULATED_BASE_TEMPERATURE_C = 8.0;
inline constexpr double SIMULATED_SEASONAL_AMPLITUDE_C = 10.0;
inline constexpr double SIMULATED_SEASONAL_STEP = 0.35;
inline constexpr double SIMULATED_DAILY_AMPLITUDE_C = 5.0;
inline constexpr double SIMULATED_PRECIPITATION_MM = 4.0;
inline constexpr double SIMULATED_WIND_BASE_MPS = 3.0;
inline constexpr double SIMULATED_WIND_DIRECTION_STEP_DEGREES = 45.0;
inline constexpr int SIMULATED_POINTS_PER_DAY = 4;
inline constexpr int SIMULATED_POINT_INTERVAL_HOURS = 6;
inline constexpr int SIMULATED_WET_DAY_PERIOD = 3;

inline constexpr int MIN_ALERT_PRIORITY = 1;
inline constexpr int MAX_ALERT_PRIORITY = 5;
inline constexpr double ALERT_EQUALITY_TOLERANCE = 1e-9;
inline constexpr int DEFAULT_ALERT_DURATION_MINUTES = 180;
inline constexpr int MIN_ALERT_DURATION_MINUTES = 1;

inline constexpr int DAYS_PER_WEEK = 7;
inline constexpr double CLIMATE_NORMAL_DEVIATION_C = 1.0;
inline constexpr double MAX_CLIMATE_PRECIPITATION_MM = 10000.0;
