#include "catch.hpp"

#include "AirQuality.hpp"
#include "CloudCover.hpp"
#include "RiskLevel.hpp"
#include "UvIndex.hpp"
#include "Visibility.hpp"
#include "WeatherExceptions.hpp"

#include <limits>

TEST_CASE("Cloud cover stores a percentage and reports oktas", "[environment]") {
    REQUIRE(CloudCover(0.0).percent() == Approx(0.0));
    REQUIRE(CloudCover(50.0).percent() == Approx(50.0));
    REQUIRE(CloudCover(0.0).oktas() == 0);
    REQUIRE(CloudCover(50.0).oktas() == 4);
    REQUIRE(CloudCover(100.0).oktas() == 8);
}

TEST_CASE("Cloud cover rejects invalid percentages", "[environment]") {
    REQUIRE_THROWS_AS(CloudCover(-1.0), InvalidMeasurementException);
    REQUIRE_THROWS_AS(CloudCover(101.0), InvalidMeasurementException);
    REQUIRE_THROWS_AS(CloudCover(std::numeric_limits<double>::quiet_NaN()),
                      InvalidMeasurementException);
}

TEST_CASE("Cloud cover classifies the sky", "[environment]") {
    REQUIRE(CloudCover(0.0).classify() == "clear");
    REQUIRE(CloudCover(12.5).classify() == "clear");
    REQUIRE(CloudCover(12.6).classify() == "few");
    REQUIRE(CloudCover(37.5).classify() == "few");
    REQUIRE(CloudCover(37.6).classify() == "scattered");
    REQUIRE(CloudCover(62.5).classify() == "scattered");
    REQUIRE(CloudCover(62.6).classify() == "broken");
    REQUIRE(CloudCover(87.5).classify() == "broken");
    REQUIRE(CloudCover(87.6).classify() == "overcast");
    REQUIRE(CloudCover(100.0).classify() == "overcast");
}

TEST_CASE("Cloud cover detects clear and overcast skies", "[environment]") {
    REQUIRE(CloudCover(12.5).is_clear());
    REQUIRE_FALSE(CloudCover(12.6).is_clear());
    REQUIRE_FALSE(CloudCover(87.5).is_overcast());
    REQUIRE(CloudCover(87.6).is_overcast());
}

TEST_CASE("Visibility stores metres and converts to kilometres", "[environment]") {
    REQUIRE(Visibility(5000.0).meters() == Approx(5000.0));
    REQUIRE(Visibility(5000.0).kilometres() == Approx(5.0));
    REQUIRE(Visibility(0.0).kilometres() == Approx(0.0));
}

TEST_CASE("Visibility rejects invalid distances", "[environment]") {
    REQUIRE_THROWS_AS(Visibility(-1.0), InvalidMeasurementException);
    REQUIRE_THROWS_AS(Visibility(100001.0), InvalidMeasurementException);
    REQUIRE_THROWS_AS(Visibility(std::numeric_limits<double>::quiet_NaN()),
                      InvalidMeasurementException);
}

TEST_CASE("Visibility classifies ranges", "[environment]") {
    REQUIRE(Visibility(999.0).classify() == "fog");
    REQUIRE(Visibility(1000.0).classify() == "poor");
    REQUIRE(Visibility(3999.0).classify() == "poor");
    REQUIRE(Visibility(4000.0).classify() == "moderate");
    REQUIRE(Visibility(9999.0).classify() == "moderate");
    REQUIRE(Visibility(10000.0).classify() == "good");
    REQUIRE(Visibility(19999.0).classify() == "good");
    REQUIRE(Visibility(20000.0).classify() == "excellent");
}

TEST_CASE("Visibility detects poor conditions and sight range", "[environment]") {
    REQUIRE(Visibility(3999.0).is_poor());
    REQUIRE_FALSE(Visibility(4000.0).is_poor());

    const Visibility visibility(1000.0);
    REQUIRE(visibility.can_see(1000.0));
    REQUIRE_FALSE(visibility.can_see(1001.0));
    REQUIRE_THROWS_AS(visibility.can_see(-1.0), InvalidMeasurementException);
    REQUIRE_THROWS_AS(visibility.can_see(std::numeric_limits<double>::quiet_NaN()),
                      InvalidMeasurementException);
}

TEST_CASE("UV index stores its value and rejects invalid values", "[environment]") {
    REQUIRE(UvIndex(7.0).value() == Approx(7.0));
    REQUIRE_THROWS_AS(UvIndex(-0.1), InvalidMeasurementException);
    REQUIRE_THROWS_AS(UvIndex(15.1), InvalidMeasurementException);
    REQUIRE_THROWS_AS(UvIndex(std::numeric_limits<double>::quiet_NaN()),
                      InvalidMeasurementException);
}

TEST_CASE("UV index maps values to risk levels", "[environment]") {
    REQUIRE(UvIndex(0.0).risk_level() == RiskLevel::Low);
    REQUIRE(UvIndex(2.9).risk_level() == RiskLevel::Low);
    REQUIRE(UvIndex(3.0).risk_level() == RiskLevel::Moderate);
    REQUIRE(UvIndex(5.9).risk_level() == RiskLevel::Moderate);
    REQUIRE(UvIndex(6.0).risk_level() == RiskLevel::High);
    REQUIRE(UvIndex(7.9).risk_level() == RiskLevel::High);
    REQUIRE(UvIndex(8.0).risk_level() == RiskLevel::VeryHigh);
    REQUIRE(UvIndex(10.9).risk_level() == RiskLevel::VeryHigh);
    REQUIRE(UvIndex(11.0).risk_level() == RiskLevel::Extreme);
    REQUIRE(UvIndex(15.0).risk_level() == RiskLevel::Extreme);
}

TEST_CASE("UV index reports harmful values and advice", "[environment]") {
    REQUIRE_FALSE(UvIndex(2.9).is_harmful());
    REQUIRE(UvIndex(3.0).is_harmful());

    REQUIRE(UvIndex(0.0).protection_advice() == "no protection needed");
    REQUIRE(UvIndex(3.0).protection_advice() == "wear sunglasses");
    REQUIRE(UvIndex(6.0).protection_advice() == "use sunscreen and a hat");
    REQUIRE(UvIndex(8.0).protection_advice() == "avoid midday sun");
    REQUIRE(UvIndex(11.0).protection_advice() == "stay indoors");
}

TEST_CASE("Air quality stores the index and rejects invalid values", "[environment]") {
    REQUIRE(AirQuality(42).air_quality_index() == 42);
    REQUIRE_THROWS_AS(AirQuality(-1), InvalidMeasurementException);
    REQUIRE_THROWS_AS(AirQuality(501), InvalidMeasurementException);
}

TEST_CASE("Air quality maps the index to categories", "[environment]") {
    REQUIRE(AirQuality(0).category() == "good");
    REQUIRE(AirQuality(50).category() == "good");
    REQUIRE(AirQuality(51).category() == "moderate");
    REQUIRE(AirQuality(100).category() == "moderate");
    REQUIRE(AirQuality(101).category() == "unhealthy for sensitive groups");
    REQUIRE(AirQuality(150).category() == "unhealthy for sensitive groups");
    REQUIRE(AirQuality(151).category() == "unhealthy");
    REQUIRE(AirQuality(200).category() == "unhealthy");
    REQUIRE(AirQuality(201).category() == "very unhealthy");
    REQUIRE(AirQuality(300).category() == "very unhealthy");
    REQUIRE(AirQuality(301).category() == "hazardous");
    REQUIRE(AirQuality(500).category() == "hazardous");
}

TEST_CASE("Air quality reports health risk and healthy range", "[environment]") {
    REQUIRE(AirQuality(50).health_risk() == RiskLevel::Low);
    REQUIRE(AirQuality(100).health_risk() == RiskLevel::Low);
    REQUIRE(AirQuality(101).health_risk() == RiskLevel::Moderate);
    REQUIRE(AirQuality(150).health_risk() == RiskLevel::Moderate);
    REQUIRE(AirQuality(151).health_risk() == RiskLevel::High);
    REQUIRE(AirQuality(200).health_risk() == RiskLevel::High);
    REQUIRE(AirQuality(201).health_risk() == RiskLevel::VeryHigh);
    REQUIRE(AirQuality(300).health_risk() == RiskLevel::VeryHigh);
    REQUIRE(AirQuality(301).health_risk() == RiskLevel::Extreme);

    REQUIRE(AirQuality(100).is_healthy());
    REQUIRE_FALSE(AirQuality(101).is_healthy());
}

TEST_CASE("Risk levels have readable names", "[environment]") {
    REQUIRE(to_string(RiskLevel::Low) == "low");
    REQUIRE(to_string(RiskLevel::Moderate) == "moderate");
    REQUIRE(to_string(RiskLevel::High) == "high");
    REQUIRE(to_string(RiskLevel::VeryHigh) == "very high");
    REQUIRE(to_string(RiskLevel::Extreme) == "extreme");
}

TEST_CASE("Environment exceptions derive from WeatherException", "[environment]") {
    REQUIRE_THROWS_AS(CloudCover(200.0), WeatherException);
    REQUIRE_THROWS_AS(Visibility(-1.0), WeatherException);
    REQUIRE_THROWS_AS(UvIndex(20.0), WeatherException);
    REQUIRE_THROWS_AS(AirQuality(600), WeatherException);
}
