#pragma once

#include "Enums.hpp"
#include "Forecast.hpp"
#include "ForecastModel.hpp"
#include "Types.hpp"

#include <optional>
#include <string>

class ModelRun {
public:
    explicit ModelRun(ForecastModel model);

    void start(Timestamp started_at);
    void complete(Forecast forecast, Timestamp finished_at);
    void fail(Timestamp finished_at);

    bool is_pending() const;
    bool is_running() const;
    bool succeeded() const;
    bool failed() const;
    double duration_minutes() const;
    std::string describe() const;

    const ForecastModel& model() const;
    ModelRunStatus status() const;
    Timestamp started_at() const;
    Timestamp finished_at() const;
    const Forecast& forecast() const;

private:
    ForecastModel model_;
    ModelRunStatus status_;
    Timestamp started_at_{};
    Timestamp finished_at_{};
    std::optional<Forecast> forecast_;
};
