# Лабораторная работа №2. Крупный ООП-проект

## Сборка и тесты

```bash
cd lab2
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Запуск программы:

```bash
cmake --build build --target lab2_cli
./build/lab2_cli
```

## Модель классов

Формат строки: `Класс | число полей | число методов | связанные классы`.
Методы указаны без геттеров и сеттеров.

| Класс | Поля | Методы | Ассоциации (связанные классы) |
|---|---:|---:|---|
| Act | 3 | 5 | Scene |
| Actor | 5 | 7 | Employee |
| Administrator | 3 | 7 | Employee |
| Auditorium | 3 | 8 | AuditoriumZone, Stage |
| AuditoriumZone | 2 | 8 | Seat, SeatRow |
| Balcony | 0 | 2 | AuditoriumZone |
| Box | 1 | 2 | AuditoriumZone |
| BoxOffice | 3 | 9 | TicketOffice |
| Cashier | 4 | 8 | Employee, Payment |
| Cast | 3 | 8 | Role |
| ClothingItem | 4 | 7 | — |
| CostumeDesigner | 4 | 7 | Employee |
| Curtain | 3 | 7 | — |
| Director | 4 | 7 | Employee |
| Discount | 4 | 8 | — |
| DressCircle | 0 | 2 | AuditoriumZone |
| Employee | 5 | 8 | Person |
| FinancialReport | 5 | 7 | — |
| Genre | 2 | 4 | — |
| Hanger | 3 | 6 | — |
| LightingEngineer | 3 | 7 | Employee |
| LightingEquipment | 4 | 6 | — |
| LostItemClaim | 4 | 6 | — |
| MakeupArtist | 4 | 7 | Employee |
| ParterreBoxes | 0 | 3 | AuditoriumZone |
| Payment | 5 | 7 | — |
| Performance | 8 | 9 | Cast, Director, Play |
| Person | 4 | 6 | — |
| Play | 4 | 6 | Act, Genre |
| Poster | 4 | 7 | — |
| PriceCategory | 2 | 4 | — |
| RearStalls | 0 | 2 | AuditoriumZone |
| Rehearsal | 5 | 7 | — |
| Reservation | 7 | 8 | — |
| Role | 4 | 5 | Actor |
| Scene | 4 | 5 | — |
| Scenographer | 4 | 7 | Employee |
| Schedule | 2 | 7 | Rehearsal, ShowSession |
| Seat | 3 | 7 | — |
| SeatRow | 2 | 5 | Seat |
| ShowSession | 6 | 7 | — |
| SoundEngineer | 3 | 7 | Employee |
| SoundEquipment | 4 | 6 | — |
| Spectator | 5 | 9 | Ticket, TicketOffice |
| Stage | 7 | 9 | LightingEquipment, SoundEquipment |
| Stalls | 0 | 2 | AuditoriumZone |
| Subscription | 6 | 8 | SubscriptionPlan |
| SubscriptionPlan | 4 | 4 | — |
| Theatre | 6 | 9 | Auditorium, BoxOffice, Ticket, TicketOffice, Wardrobe, WardrobeRecord |
| Ticket | 7 | 8 | Discount |
| TicketOffice | 5 | 12 | Reservation, Ticket |
| Token | 4 | 7 | — |
| Troupe | 4 | 7 | Actor, Director |
| Usher | 3 | 7 | Employee |
| Wardrobe | 7 | 12 | Hanger, LostItemClaim, Token, WardrobeRecord |
| WardrobeRecord | 5 | 5 | — |
| Исключения | 0 | 16 | TheatreException и 15 специализированных |

### Исключения (16)

- TheatreException
- ActorUnavailableException
- InvalidDiscountException
- InvalidTicketException
- InvalidTokenStateException
- NoAvailableTokensException
- NotEnoughFundsException
- PaymentDeclinedException
- PerformanceNotFoundException
- ScheduleConflictException
- SeatAlreadySoldException
- SeatNotFoundException
- TicketOfficeClosedException
- TokenAlreadyIssuedException
- TokenAlreadyLostException
- WardrobeAlreadyClosedException

### Итоговая статистика

| Показатель | Значение |
|---|---:|
| Поля | 210 |
| Поведения | 383 |
| Ассоциации | 55 |
| Исключения | 16 |
