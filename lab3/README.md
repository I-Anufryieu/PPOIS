#### Сборка и тесты

```bash
cd lab3
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Запуск программы:

```bash
cmake --build build --target weather_cli
./build/weather_cli
```

## Модель классов

Формат строки: `Класс | число полей | число методов | связанные классы`.
Методы указаны без геттеров и сеттеров

| Класс | Поля | Методы | Ассоциации (связанные классы) |
|---|---:|---:|---|
| AirQuality | 1 | 3 | — |
| Alert | 8 | 4 | AlertLevel |
| AlertChannel | 5 | 2 | — |
| AlertEngine | 3 | 3 | AlertHistory, AlertRule |
| AlertHistory | 2 | 10 | Alert |
| AlertLevel | 2 | 5 | — |
| AlertRule | 9 | 4 | AlertLevel |
| AlertService | 1 | 2 | AlertEngine |
| ClimateReport | 2 | 4 | — |
| CloudCover | 1 | 2 | — |
| ConfidenceInterval | 3 | 5 | — |
| Coordinates | 3 | 4 | — |
| DailyReport | 1 | 2 | ForecastDay |
| DateRange | 2 | 4 | — |
| Forecast | 4 | 7 | ForecastDay, GeoLocation |
| ForecastAccuracy | 2 | 6 | — |
| ForecastComparison | 1 | 4 | — |
| ForecastDay | 2 | 6 | DateRange, ForecastPoint |
| ForecastModel | 6 | 4 | — |
| ForecastPoint | 5 | 4 | ConfidenceInterval, Precipitation, Temperature, Wind |
| ForecastProvider | 0 | 0 | — |
| ForecastService | 1 | 6 | ForecastProvider |
| ForecastTrend | 4 | 3 | — |
| GeoLocation | 5 | 2 | Coordinates, TimeZone |
| Humidity | 1 | 3 | — |
| ModelRun | 5 | 8 | Forecast, ForecastModel |
| Notification | 8 | 4 | Alert, AlertChannel, User |
| NotificationService | 1 | 5 | Notification |
| Precipitation | 2 | 5 | — |
| Pressure | 1 | 3 | — |
| Report | 4 | 2 | DateRange, GeoLocation |
| ReportBuilder | 0 | 3 | — |
| ReportStatistics | 1 | 6 | — |
| Sensor | 10 | 6 | — |
| SensorReading | 6 | 4 | — |
| SimulatedForecastProvider | 1 | 4 | ForecastModel |
| StationNetwork | 2 | 10 | WeatherStation |
| StationService | 1 | 11 | StationNetwork |
| Subscriber | 6 | 10 | AlertChannel, AlertLevel, User |
| SubscriptionService | 2 | 7 | NotificationService, Subscriber |
| Temperature | 1 | 6 | — |
| TimeZone | 2 | 2 | — |
| User | 6 | 2 | — |
| UvIndex | 1 | 3 | — |
| Visibility | 1 | 4 | — |
| WeatherException | 0 | 1 | — |
| WeatherFacade | 4 | 5 | AlertService, ForecastService, StationService, SubscriptionService |
| WeatherQuery | 3 | 2 | DateRange, GeoLocation |
| WeatherStation | 8 | 8 | GeoLocation, Sensor, SensorReading |
| WeeklyReport | 1 | 8 | ForecastDay |
| Wind | 2 | 5 | — |

Наследование в счёт ассоциаций не входит: в таблице указаны только связи через поля
и параметры методов. Иерархия (`SimulatedForecastProvider → ForecastProvider`,
отчёты → `Report`, `WeatherException` → специализированные исключения) описана
отдельно и в статистику ассоциаций не включена.

#### Исключения (12)

- DuplicateStationException
- ForecastUnavailableException
- InvalidAlertException
- InvalidCoordinatesException
- InvalidDateRangeException
- InvalidForecastException
- InvalidMeasurementException
- InvalidReportException
- InvalidStationException
- InvalidTimeZoneException
- SensorUnavailableException
- WeatherException

### Итоговая статистика

| Показатель | Значение |
|---|---:|
| Поля | 153 |
| Поведения | 233 |
| Ассоциации (поля и параметры) | 44 |
| Исключения | 12 |
