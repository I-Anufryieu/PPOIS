#include "catch.hpp"

#include "Constants.hpp"
#include "DateRange.hpp"
#include "Enums.hpp"
#include "Forecast.hpp"
#include "ForecastDay.hpp"
#include "ForecastModel.hpp"
#include "ForecastPoint.hpp"
#include "ModelRun.hpp"
#include "Precipitation.hpp"
#include "Temperature.hpp"
#include "WeatherExceptions.hpp"
#include "Wind.hpp"
#include "test_factories.hpp"

#include <limits>

namespace {

ForecastModel make_model(const std::string& name = "GFS",
                         const std::string& version = "16.0") {
    return ForecastModel(name, version, 13.0, 16, 1.5);
}

Forecast make_forecast() {
    Forecast forecast(make_location("Minsk", 53.9, 27.5667), "GFS", at_minutes(0));
    ForecastDay day(
        DateRange(at_minutes(0), at_minutes(HOURS_PER_DAY * MINUTES_PER_HOUR)));
    day.add_point(ForecastPoint(
        at_minutes(180), Temperature(10.0), Wind(5.0, 180.0),
        Precipitation(0.0, PrecipitationType::None),
        ConfidenceInterval(8.0, 12.0, 0.9)));
    forecast.add_day(day);
    return forecast;
}

}

TEST_CASE("Forecast model stores metadata", "[forecast][models]") {
    const ForecastModel model("GFS", "16.0", 13.0, 16, 1.5);

    REQUIRE(model.name() == "GFS");
    REQUIRE(model.version() == "16.0");
    REQUIRE(model.resolution_km() == Approx(13.0));
    REQUIRE(model.max_horizon_days() == 16);
    REQUIRE(model.expected_error_c() == Approx(1.5));
    REQUIRE(model.full_name() == "GFS 16.0");
    REQUIRE(model.describe() == "GFS 16.0, 13.0 km, 16 days, +/-1.5 C");
}

TEST_CASE("Forecast model stores its provider", "[forecast][models]") {
    const ForecastModel model("GFS", "16.0", 13.0, 16, 1.5, "NOAA");

    REQUIRE(model.provider() == "NOAA");
    REQUIRE(model.describe() ==
            "GFS 16.0, 13.0 km, 16 days, +/-1.5 C, by NOAA");
}

TEST_CASE("Forecast model uses a default expected error", "[forecast][models]") {
    const ForecastModel model("ICON", "2.6", 2.0, 7);

    REQUIRE(model.expected_error_c() == Approx(DEFAULT_FORECAST_TOLERANCE_C));
}

TEST_CASE("Forecast model checks its horizon", "[forecast][models]") {
    const ForecastModel model("GFS", "16.0", 13.0, 16);

    REQUIRE(model.covers(
        DateRange(at_minutes(0), at_minutes(16 * HOURS_PER_DAY * MINUTES_PER_HOUR))));
    REQUIRE(model.covers(DateRange(at_minutes(0), at_minutes(0))));
    REQUIRE_FALSE(model.covers(DateRange(
        at_minutes(0), at_minutes(16 * HOURS_PER_DAY * MINUTES_PER_HOUR + 1))));
}

TEST_CASE("Forecast model accepts boundary values", "[forecast][models]") {
    const ForecastModel minimal("A", "1", MIN_MODEL_RESOLUTION_KM, 1, 0.0);
    const ForecastModel maximal("B", "2", MAX_MODEL_RESOLUTION_KM,
                                MAX_FORECAST_DAYS, MAX_MODEL_EXPECTED_ERROR_C);

    REQUIRE(minimal.covers(DateRange(at_minutes(0), at_minutes(HOURS_PER_DAY *
                                                              MINUTES_PER_HOUR))));
    REQUIRE(maximal.max_horizon_days() == MAX_FORECAST_DAYS);
}

TEST_CASE("Forecast model rejects invalid metadata", "[forecast][models]") {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double infinity = std::numeric_limits<double>::infinity();

    REQUIRE_THROWS_AS(ForecastModel("", "16.0", 13.0, 16),
                      InvalidForecastException);
    REQUIRE_THROWS_AS(ForecastModel("GFS", "", 13.0, 16),
                      InvalidForecastException);
    REQUIRE_THROWS_AS(ForecastModel("GFS", "16.0", 0.0, 16),
                      InvalidForecastException);
    REQUIRE_THROWS_AS(ForecastModel("GFS", "16.0", -1.0, 16),
                      InvalidForecastException);
    REQUIRE_THROWS_AS(ForecastModel("GFS", "16.0", nan, 16),
                      InvalidForecastException);
    REQUIRE_THROWS_AS(ForecastModel("GFS", "16.0", infinity, 16),
                      InvalidForecastException);
    REQUIRE_THROWS_AS(
        ForecastModel("GFS", "16.0", MAX_MODEL_RESOLUTION_KM + 0.1, 16),
        InvalidForecastException);
    REQUIRE_THROWS_AS(ForecastModel("GFS", "16.0", 13.0, 0),
                      InvalidForecastException);
    REQUIRE_THROWS_AS(
        ForecastModel("GFS", "16.0", 13.0, MAX_FORECAST_DAYS + 1),
        InvalidForecastException);
    REQUIRE_THROWS_AS(ForecastModel("GFS", "16.0", 13.0, 16, -0.1),
                      InvalidForecastException);
    REQUIRE_THROWS_AS(ForecastModel("GFS", "16.0", 13.0, 16, nan),
                      InvalidForecastException);
    REQUIRE_THROWS_AS(
        ForecastModel("GFS", "16.0", 13.0, 16, MAX_MODEL_EXPECTED_ERROR_C + 0.1),
        InvalidForecastException);
}

TEST_CASE("Model run starts in a pending state", "[forecast][models]") {
    const ModelRun run(make_model());

    REQUIRE(run.status() == ModelRunStatus::Pending);
    REQUIRE(run.is_pending());
    REQUIRE_FALSE(run.is_running());
    REQUIRE_FALSE(run.succeeded());
    REQUIRE_FALSE(run.failed());
    REQUIRE(run.model().full_name() == "GFS 16.0");
    REQUIRE(run.describe() == "GFS 16.0: pending");
    REQUIRE_THROWS_AS(run.started_at(), InvalidForecastException);
    REQUIRE_THROWS_AS(run.finished_at(), InvalidForecastException);
    REQUIRE_THROWS_AS(run.duration_minutes(), InvalidForecastException);
    REQUIRE_THROWS_AS(run.forecast(), InvalidForecastException);
}

TEST_CASE("Model run completes a started run", "[forecast][models]") {
    ModelRun run(make_model());
    run.start(at_minutes(0));

    REQUIRE(run.is_running());
    REQUIRE(run.status() == ModelRunStatus::Running);
    REQUIRE(run.started_at() == at_minutes(0));
    REQUIRE(run.describe() == "GFS 16.0: running");
    REQUIRE_THROWS_AS(run.finished_at(), InvalidForecastException);
    REQUIRE_THROWS_AS(run.duration_minutes(), InvalidForecastException);
    REQUIRE_THROWS_AS(run.forecast(), InvalidForecastException);

    run.complete(make_forecast(), at_minutes(90));

    REQUIRE(run.succeeded());
    REQUIRE(run.status() == ModelRunStatus::Completed);
    REQUIRE(run.finished_at() == at_minutes(90));
    REQUIRE(run.duration_minutes() == Approx(90.0));
    REQUIRE(run.forecast().day_count() == 1);
    REQUIRE(run.forecast().model_name() == "GFS");
    REQUIRE(run.describe() == "GFS 16.0: completed in 90.0 min");
    REQUIRE_THROWS_AS(run.complete(make_forecast(), at_minutes(120)),
                      InvalidForecastException);
    REQUIRE_THROWS_AS(run.fail(at_minutes(120)), InvalidForecastException);
}

TEST_CASE("Model run can fail", "[forecast][models]") {
    ModelRun run(make_model());
    run.start(at_minutes(10));
    run.fail(at_minutes(40));

    REQUIRE(run.failed());
    REQUIRE(run.status() == ModelRunStatus::Failed);
    REQUIRE(run.finished_at() == at_minutes(40));
    REQUIRE(run.duration_minutes() == Approx(30.0));
    REQUIRE(run.describe() == "GFS 16.0: failed after 30.0 min");
    REQUIRE_THROWS_AS(run.forecast(), InvalidForecastException);
}

TEST_CASE("Model run rejects invalid transitions", "[forecast][models]") {
    ModelRun run(make_model());

    REQUIRE_THROWS_AS(run.complete(make_forecast(), at_minutes(1)),
                      InvalidForecastException);
    REQUIRE_THROWS_AS(run.fail(at_minutes(1)), InvalidForecastException);

    run.start(at_minutes(10));
    REQUIRE_THROWS_AS(run.start(at_minutes(11)), InvalidForecastException);
    REQUIRE_THROWS_AS(run.complete(make_forecast(), at_minutes(5)),
                      InvalidForecastException);
    REQUIRE_THROWS_AS(run.fail(at_minutes(5)), InvalidForecastException);
    REQUIRE(run.is_running());

    run.complete(make_forecast(), at_minutes(10));
    REQUIRE(run.succeeded());
    REQUIRE_THROWS_AS(run.start(at_minutes(20)), InvalidForecastException);
}

TEST_CASE("Model run statuses have readable names", "[forecast][models]") {
    REQUIRE(to_string(ModelRunStatus::Pending) == "pending");
    REQUIRE(to_string(ModelRunStatus::Running) == "running");
    REQUIRE(to_string(ModelRunStatus::Completed) == "completed");
    REQUIRE(to_string(ModelRunStatus::Failed) == "failed");
}

TEST_CASE("Model errors are weather exceptions", "[forecast][models]") {
    REQUIRE_THROWS_AS(ForecastModel("", "16.0", 13.0, 16), WeatherException);

    const ModelRun run(make_model());
    REQUIRE_THROWS_AS(run.started_at(), WeatherException);
}
