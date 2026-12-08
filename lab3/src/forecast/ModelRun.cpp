#include "ModelRun.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"

#include <chrono>
#include <iomanip>
#include <sstream>
#include <utility>

ModelRun::ModelRun(ForecastModel model)
    : model_(std::move(model)), status_(ModelRunStatus::Pending) {}

void ModelRun::start(Timestamp started_at) {
    if (status_ != ModelRunStatus::Pending) {
        throw InvalidForecastException("Прогон модели уже запущен");
    }
    started_at_ = started_at;
    status_ = ModelRunStatus::Running;
}

void ModelRun::complete(Forecast forecast, Timestamp finished_at) {
    if (status_ != ModelRunStatus::Running) {
        throw InvalidForecastException(
            "Завершить можно только запущенный прогон модели");
    }
    if (finished_at < started_at_) {
        throw InvalidForecastException(
            "Время завершения раньше времени запуска модели");
    }
    finished_at_ = finished_at;
    forecast_ = std::move(forecast);
    status_ = ModelRunStatus::Completed;
}

void ModelRun::fail(Timestamp finished_at) {
    if (status_ != ModelRunStatus::Running) {
        throw InvalidForecastException(
            "Прервать можно только запущенный прогон модели");
    }
    if (finished_at < started_at_) {
        throw InvalidForecastException(
            "Время завершения раньше времени запуска модели");
    }
    finished_at_ = finished_at;
    status_ = ModelRunStatus::Failed;
}

bool ModelRun::is_pending() const {
    return status_ == ModelRunStatus::Pending;
}

bool ModelRun::is_running() const {
    return status_ == ModelRunStatus::Running;
}

bool ModelRun::succeeded() const {
    return status_ == ModelRunStatus::Completed;
}

bool ModelRun::failed() const {
    return status_ == ModelRunStatus::Failed;
}

double ModelRun::duration_minutes() const {
    if (!succeeded() && !failed()) {
        throw InvalidForecastException("Прогон модели ещё не завершён");
    }
    const auto seconds = std::chrono::duration_cast<std::chrono::seconds>(
                             finished_at_ - started_at_)
                             .count();
    return static_cast<double>(seconds) / SECONDS_PER_MINUTE;
}

std::string ModelRun::describe() const {
    std::ostringstream stream;
    stream << model_.full_name() << ": ";
    switch (status_) {
        case ModelRunStatus::Pending:
            stream << "pending";
            break;
        case ModelRunStatus::Running:
            stream << "running";
            break;
        case ModelRunStatus::Completed:
            stream << std::fixed << std::setprecision(1) << "completed in "
                   << duration_minutes() << " min";
            break;
        case ModelRunStatus::Failed:
            stream << std::fixed << std::setprecision(1) << "failed after "
                   << duration_minutes() << " min";
            break;
    }
    return stream.str();
}

const ForecastModel& ModelRun::model() const {
    return model_;
}

ModelRunStatus ModelRun::status() const {
    return status_;
}

Timestamp ModelRun::started_at() const {
    if (status_ == ModelRunStatus::Pending) {
        throw InvalidForecastException("Прогон модели ещё не запущен");
    }
    return started_at_;
}

Timestamp ModelRun::finished_at() const {
    if (!succeeded() && !failed()) {
        throw InvalidForecastException("Прогон модели ещё не завершён");
    }
    return finished_at_;
}

const Forecast& ModelRun::forecast() const {
    if (!forecast_) {
        throw InvalidForecastException("Прогноз ещё не получен");
    }
    return *forecast_;
}
