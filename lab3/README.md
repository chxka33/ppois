### Сборка и запуск

```bash
cmake -B build
cmake --build build
```

- Запуск интерактивного CLI-приложения:
  ```bash
  ./build/museum_cli
  ```
- Запуск модульных тестов (Catch2):
  ```bash
  ./build/museum_tests
  ```
- Сборка с покрытием кода (`ENABLE_COVERAGE`):
  ```bash
  cmake -B build -DENABLE_COVERAGE=ON
  cmake --build build
  ```

## Lab3 Class Model

Формат строки: `Класс | число полей | число методов | связанные классы`.

| Класс | Поля | Методы | Ассоциации (связанные классы) |
|---|---|---|---|
| Address | 5 | 3 | — |
| AnalyticsReport | 6 | 3 | Money, VisitorFeedback |
| Archivist | 2 | 3 | ContactInfo, Employee, Exhibit, Money, ProvenanceRecord |
| Artifact | 3 | 3 | Author, ConditionReport, Dimensions, Exhibit, HistoricalPeriod, Material, Money, ProvenanceRecord |
| AudioGuide | 5 | 4 | Visitor |
| AuditLogEntry | 4 | 3 | — |
| Author | 5 | 3 | — |
| BudgetAccount | 4 | 5 | Donation, Money |
| ClimateReading | 4 | 3 | — |
| ClimateSensor | 7 | 3 | ClimateReading |
| ConditionReport | 5 | 3 | — |
| ContactInfo | 3 | 3 | — |
| Curator | 2 | 3 | ContactInfo, Employee, Exhibit, Exhibition, Money |
| Dimensions | 4 | 3 | — |
| DisplayCase | 5 | 3 | Dimensions, Exhibit |
| Donation | 5 | 2 | Money |
| Employee | 6 | 4 | ContactInfo, Money |
| Exhibit | 11 | 7 | Author, ConditionReport, Dimensions, HistoricalPeriod, Material, Money, ProvenanceRecord |
| Exhibition | 8 | 5 | Exhibit, ExhibitionHall |
| ExhibitionCatalog | 5 | 4 | Exhibit, Money |
| ExhibitionHall | 7 | 5 | ClimateSensor, DisplayCase, Exhibit |
| GuidedTour | 7 | 4 | TimeSlot, Visitor |
| HistoricalPeriod | 4 | 3 | — |
| InsurancePolicy | 5 | 3 | Exhibit, Money |
| InventoryAudit | 6 | 3 | Exhibit |
| LoanAgreement | 8 | 4 | Exhibit, Money, PartnerMuseum |
| Material | 4 | 3 | — |
| MembershipCard | 5 | 3 | Money |
| Money | 3 | 4 | — |
| Museum | 16 | 12 | Address, AnalyticsReport, BudgetAccount, Donation, Exhibit, Exhibition, ExhibitionHall, GuidedTour, LoanAgreement, Money, MuseumShop, RestorationLab, SecuritySystem, StaffDirectory, StorageVault, Ticket, TicketOffice, TourSchedule, Visitor, VisitorFeedback |
| MuseumShop | 3 | 4 | Money, SouvenirItem |
| Painting | 3 | 3 | Author, ConditionReport, Dimensions, Exhibit, HistoricalPeriod, Material, Money, ProvenanceRecord |
| PartnerMuseum | 5 | 3 | Address, ContactInfo |
| ProvenanceRecord | 5 | 3 | — |
| RestorationLab | 4 | 4 | Exhibit, Money, RestorationTask |
| RestorationTask | 7 | 3 | Exhibit, Money |
| Restorer | 3 | 3 | ContactInfo, Employee, Exhibit, Material, Money, RestorationTask |
| Sculpture | 3 | 3 | Author, ConditionReport, Dimensions, Exhibit, HistoricalPeriod, Material, Money, ProvenanceRecord |
| SecurityGuard | 2 | 3 | ContactInfo, Employee, Money, SecuritySystem, SecurityZone |
| SecuritySystem | 4 | 5 | AuditLogEntry, SecurityZone |
| SecurityZone | 5 | 4 | — |
| SouvenirItem | 4 | 3 | Money |
| StaffDirectory | 3 | 4 | Employee, Money, TimeSlot |
| StorageRack | 5 | 3 | Exhibit |
| StorageVault | 4 | 4 | ClimateSensor, Exhibit, StorageRack |
| Ticket | 7 | 3 | Money, Visitor |
| TicketOffice | 4 | 4 | Exhibition, Money, Ticket, Visitor |
| TimeSlot | 3 | 3 | — |
| TourGuide | 2 | 3 | ContactInfo, Employee, GuidedTour, Money |
| TourSchedule | 2 | 4 | GuidedTour, TimeSlot |
| Visitor | 5 | 4 | ContactInfo, Exhibition, MembershipCard |
| VisitorFeedback | 5 | 3 | — |

### Исключения (13)

- MuseumException
- ClimateViolationException
- ExhibitNotFoundException
- ExhibitUnavailableException
- HallCapacityExceededException
- InsufficientFundsException
- InvalidExhibitDataException
- InvalidTicketException
- LoanAgreementException
- RestorationException
- SecurityBreachException
- TourScheduleConflictException
- VisitorNotFoundException

### Итоговая статистика

| Показатель | Значение |
|---|---|
| Классы | 52 (65 с учётом классов исключений) |
| Поля | 252 |
| Поведения | 190 (всего методов с геттерами — 436) |
| Ассоциации | 133 |
| Исключения | 13 |
