#### Lab 2 build and tests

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

### Lab 2 class model

The table counts declared fields and public methods in the corresponding
headers. Constructors and destructors are included in the method count.

| Class | Fields | Methods | Associations (related classes) |
|---|---:|---:|---|
| Act | 3 | 8 | Scene |
| Actor | 5 | 11 | Employee |
| Administrator | 3 | 9 | Employee |
| Auditorium | 3 | 11 | AuditoriumZone, Stage |
| AuditoriumZone | 2 | 14 | Seat, SeatRow |
| Balcony | 0 | 4 | AuditoriumZone |
| Box | 1 | 5 | AuditoriumZone |
| BoxOffice | 3 | 11 | TicketOffice |
| Cashier | 4 | 11 | Employee, Payment |
| Cast | 3 | 11 | Role |
| ClothingItem | 4 | 10 | — |
| CostumeDesigner | 4 | 10 | Employee |
| Curtain | 3 | 9 | — |
| Director | 4 | 10 | Employee |
| Discount | 4 | 11 | — |
| DressCircle | 0 | 4 | AuditoriumZone |
| Employee | 5 | 12 | Person |
| FinancialReport | 5 | 12 | — |
| Genre | 2 | 6 | — |
| Hanger | 3 | 8 | — |
| LightingEngineer | 3 | 9 | Employee |
| LightingEquipment | 4 | 10 | — |
| LostItemClaim | 4 | 9 | — |
| MakeupArtist | 4 | 10 | Employee |
| ParterreBoxes | 0 | 5 | AuditoriumZone |
| Payment | 5 | 10 | — |
| Performance | 8 | 15 | Cast, Director, Play |
| Person | 4 | 10 | — |
| Play | 4 | 10 | Act, Genre |
| Poster | 4 | 10 | — |
| PriceCategory | 2 | 6 | — |
| RearStalls | 0 | 4 | AuditoriumZone |
| Rehearsal | 5 | 11 | — |
| Reservation | 7 | 14 | — |
| Role | 4 | 8 | Actor |
| Scene | 4 | 9 | — |
| Scenographer | 4 | 10 | Employee |
| Schedule | 2 | 9 | Rehearsal, ShowSession |
| Seat | 3 | 10 | — |
| SeatRow | 2 | 8 | Seat |
| ShowSession | 6 | 12 | — |
| SoundEngineer | 3 | 9 | Employee |
| SoundEquipment | 4 | 10 | — |
| Spectator | 5 | 13 | Ticket, TicketOffice |
| Stage | 7 | 16 | LightingEquipment, SoundEquipment |
| Stalls | 0 | 4 | AuditoriumZone |
| Subscription | 6 | 13 | SubscriptionPlan |
| SubscriptionPlan | 4 | 8 | — |
| Theatre | 6 | 14 | Auditorium, BoxOffice, Ticket, TicketOffice, Wardrobe, WardrobeRecord |
| TheatreException | 0 | 1 | Specialized exceptions |
| Ticket | 7 | 14 | Discount |
| TicketOffice | 5 | 15 | Reservation, Ticket |
| Token | 4 | 9 | — |
| Troupe | 4 | 13 | Actor, Director |
| Usher | 3 | 9 | Employee |
| Wardrobe | 7 | 17 | Hanger, LostItemClaim, Token, WardrobeRecord |
| WardrobeRecord | 5 | 9 | — |

#### Lab 2 exceptions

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

#### Lab 2 model statistics

| Metric | Value |
|---|---:|
| Declared types | 57 |
| Enums | 2 |
| Fields | 210 |
| Methods | 176 |
| Associations | 55 |
| Specialized exceptions | 15 |
