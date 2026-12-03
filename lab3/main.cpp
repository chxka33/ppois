#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <vector>

#include "common/address.hpp"
#include "museum/analytics_report.hpp"
#include "exhibits/artifact.hpp"
#include "visitors/audio_guide.hpp"
#include "exhibits/author.hpp"
#include "finance/budget_account.hpp"
#include "facilities/climate_sensor.hpp"
#include "exhibits/condition_report.hpp"
#include "common/contact_info.hpp"
#include "staff/curator.hpp"
#include "common/dimensions.hpp"
#include "facilities/display_case.hpp"
#include "finance/donation.hpp"
#include "staff/employee.hpp"
#include "exhibits/exhibit.hpp"
#include "exhibitions/exhibition.hpp"
#include "facilities/exhibition_hall.hpp"
#include "exhibitions/guided_tour.hpp"
#include "exhibits/historical_period.hpp"
#include "exhibitions/insurance_policy.hpp"
#include "exhibitions/loan_agreement.hpp"
#include "exhibits/material.hpp"
#include "visitors/membership_card.hpp"
#include "common/money.hpp"
#include "museum/museum.hpp"
#include "exceptions/museum_exception.hpp"
#include "finance/museum_shop.hpp"
#include "exhibits/painting.hpp"
#include "exhibitions/partner_museum.hpp"
#include "exhibits/provenance_record.hpp"
#include "facilities/restoration_lab.hpp"
#include "staff/restorer.hpp"
#include "exhibits/sculpture.hpp"
#include "staff/security_guard.hpp"
#include "museum/security_system.hpp"
#include "museum/security_zone.hpp"
#include "finance/souvenir_item.hpp"
#include "staff/staff_directory.hpp"
#include "facilities/storage_rack.hpp"
#include "facilities/storage_vault.hpp"
#include "finance/ticket.hpp"
#include "finance/ticket_office.hpp"
#include "common/time_slot.hpp"
#include "staff/tour_guide.hpp"
#include "exhibitions/tour_schedule.hpp"
#include "visitors/visitor.hpp"
#include "visitors/visitor_feedback.hpp"

namespace {

constexpr int kCurrentYear = 2026;
constexpr const char* kCurrentDate = "2026-12-03";
constexpr const char* kDefaultExhibitionStart = "2026-01-01";
constexpr const char* kDefaultExhibitionEnd = "2026-12-31";

constexpr double kInitialBudgetRub = 250000.0;
constexpr double kBaseTicketPriceRub = 500.0;
constexpr int kVaultCapacityRacks = 4;
constexpr int kLabMaxConcurrentTasks = 5;

constexpr int kHall1Floor = 1;
constexpr int kHall1Capacity = 15;
constexpr int kHall2Floor = 2;
constexpr int kHall2Capacity = 10;

constexpr double kHallMinTempC = 18.0;
constexpr double kHallMaxTempC = 22.0;
constexpr double kHallMinHumidityPct = 45.0;
constexpr double kHallMaxHumidityPct = 55.0;

constexpr double kGoldDiscountPercent = 25.0;
constexpr int kCardExpiryYear = 2027;
constexpr int kDefaultTourMaxGroup = 15;
constexpr int kTourStartHour = 11;
constexpr int kTourDurationHours = 2;
constexpr int kDefaultBatteryUsed = 25;

constexpr double kDefaultExhibitWidthCm = 50.0;
constexpr double kDefaultExhibitHeightCm = 60.0;
constexpr double kDefaultExhibitDepthCm = 15.0;
constexpr double kDefaultExhibitWeightKg = 12.0;
constexpr int kDefaultMaterialFragility = 2;
constexpr int kDefaultConditionScore = 9;
constexpr int kRestorationTargetScore = 9;
constexpr double kDefaultRestorationCostRub = 15000.0;

constexpr double kCuratorSalaryRub = 120000.0;
constexpr double kRestorerSalaryRub = 110000.0;
constexpr double kGuideSalaryRub = 85000.0;
constexpr double kGuardSalaryRub = 90000.0;
constexpr double kNewStaffSalaryRub = 80000.0;

constexpr double kAlbumPriceRub = 1200.0;
constexpr int kAlbumStock = 12;
constexpr double kMagnetPriceRub = 250.0;
constexpr int kMagnetStock = 20;

constexpr double kDemoExhibitValueRub = 2000000.0;
constexpr double kDemoLoanInsuranceRub = 3000000.0;
constexpr double kDemoDonationRub = 50000.0;
constexpr int kDemoFeedbackRating = 5;

constexpr int kInitialExhibitNumber = 4;
constexpr int kInitialExhibitionNumber = 2;
constexpr int kInitialVisitorNumber = 3;
constexpr int kInitialEmployeeNumber = 5;
constexpr int kInitialTourNumber = 2;
constexpr int kInitialTaskNumber = 1;
constexpr int kInitialLoanNumber = 1;
constexpr int kInitialDonationNumber = 1;
constexpr int kInitialFeedbackNumber = 1;
constexpr int kInitialReportNumber = 1;

struct MuseumContext {
    std::string todayDate;
    int currentYear;
    museum::Museum museum;
    std::vector<museum::Visitor> visitors;
    std::vector<museum::AudioGuide> audioGuides;
    std::vector<museum::PartnerMuseum> partners;
    std::vector<museum::InsurancePolicy> policies;
    int nextExhibitNumber;
    int nextExhibitionNumber;
    int nextVisitorNumber;
    int nextEmployeeNumber;
    int nextTourNumber;
    int nextTaskNumber;
    int nextLoanNumber;
    int nextDonationNumber;
    int nextFeedbackNumber;
    int nextReportNumber;
};

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string input;
    if (!std::getline(std::cin >> std::ws, input)) {
        return "";
    }
    return input;
}

double readDouble(const std::string& prompt) {
    std::cout << prompt;
    double value = 0.0;
    if (!(std::cin >> value)) {
        if (std::cin.eof()) {
            return 0.0;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return 0.0;
    }
    return value;
}

int readInt(const std::string& prompt) {
    std::cout << prompt;
    int value = 0;
    if (!(std::cin >> value)) {
        if (std::cin.eof()) {
            return -1;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1;
    }
    return value;
}

std::string exhibitStatusToString(museum::ExhibitStatus status) {
    switch (status) {
        case museum::ExhibitStatus::InStorage:
            return "В хранилище";
        case museum::ExhibitStatus::OnDisplay:
            return "На экспозиции";
        case museum::ExhibitStatus::InRestoration:
            return "На реставрации";
        case museum::ExhibitStatus::OnLoan:
            return "На выездной выставке";
    }
    return "Неизвестно";
}

bool printExhibitsList(const MuseumContext& context) {
    const auto& exhibits = context.museum.exhibits();
    if (exhibits.empty()) {
        std::cout << "Список экспонатов пуст. Сначала зарегистрируйте экспонат (пункт 1).\n";
        return false;
    }
    std::cout << "\nДоступные экспонаты:\n";
    for (const auto& exhibit : exhibits) {
        std::cout << "  - ID: " << exhibit->inventoryId() << " | " << exhibit->title()
                  << " | Статус: " << exhibitStatusToString(exhibit->status())
                  << " | Состояние: " << exhibit->condition().scoreOutOf10() << "/10"
                  << " | Оценка: " << exhibit->estimatedValue().convertToRub() << " RUB\n";
    }
    return true;
}

bool printHallsList(const MuseumContext& context) {
    const auto& halls = context.museum.halls();
    if (halls.empty()) {
        std::cout << "Список выставочных залов пуст.\n";
        return false;
    }
    std::cout << "\nДоступные выставочные залы:\n";
    for (const auto& hall : halls) {
        std::cout << "  - ID: " << hall.hallId() << " | " << hall.name()
                  << " | Этаж: " << hall.floorNumber()
                  << " | Занято: " << hall.currentExhibitIds().size() << "/" << hall.maxCapacity()
                  << " | Витрин: " << hall.displayCases().size() << "\n";
    }
    return true;
}

bool printExhibitionsList(const MuseumContext& context) {
    const auto& exhibitions = context.museum.exhibitions();
    if (exhibitions.empty()) {
        std::cout << "Список выставок пуст. Сначала откройте выставку (пункт 4).\n";
        return false;
    }
    std::cout << "\nТекущие выставки:\n";
    for (const auto& exhibition : exhibitions) {
        std::cout << "  - ID: " << exhibition.exhibitionId() << " | " << exhibition.title()
                  << " (" << exhibition.theme() << ")"
                  << " | Статус: " << (exhibition.isActive() ? "Открыта" : "Закрыта") << "\n";
    }
    return true;
}

bool printVisitorsList(const MuseumContext& context) {
    if (context.visitors.empty()) {
        std::cout << "Список посетителей пуст. Сначала зарегистрируйте посетителя (пункт 3 или 13).\n";
        return false;
    }
    std::cout << "\nЗарегистрированные посетители:\n";
    for (const auto& visitor : context.visitors) {
        std::cout << "  - ID: " << visitor.visitorId() << " | " << visitor.fullName()
                  << " | Скидка: " << visitor.getEligibleDiscount(context.currentYear) << "%"
                  << " | Посещено выставок: " << visitor.visitedExhibitionIds().size() << "\n";
    }
    return true;
}

bool printEmployeesList(MuseumContext& context) {
    const auto& employees = context.museum.staff().employees();
    if (employees.empty()) {
        std::cout << "Список сотрудников пуст.\n";
        return false;
    }
    std::cout << "\nТекущие сотрудники музея:\n";
    for (const auto& emp : employees) {
        std::cout << "  - ID: " << emp.employeeId() << " | " << emp.fullName()
                  << " | Должность: " << emp.role()
                  << " | Оклад: " << emp.monthlySalary().convertToRub() << " RUB"
                  << " | Статус: " << (emp.isActive() ? "Активен" : "Уволен") << "\n";
    }
    return true;
}

bool printAudioGuidesList(const MuseumContext& context) {
    if (context.audioGuides.empty()) {
        std::cout << "Аудиогиды отсутствуют.\n";
        return false;
    }
    std::cout << "\nДоступные аудиогиды:\n";
    for (const auto& guide : context.audioGuides) {
        std::cout << "  - ID: " << guide.deviceId() << " | Язык: " << guide.language()
                  << " | Заряд: " << guide.batteryPercent() << "%"
                  << " | Статус: " << (guide.isAvailable() ? "Свободен" : ("Выдан " + guide.assignedVisitorId()))
                  << "\n";
    }
    return true;
}

bool printPartnersList(const MuseumContext& context) {
    if (context.partners.empty()) {
        std::cout << "Список музеев-партнёров пуст.\n";
        return false;
    }
    std::cout << "\nМузеи-партнёры:\n";
    for (const auto& partner : context.partners) {
        std::cout << "  - ID: " << partner.institutionId() << " | " << partner.name()
                  << " | Доверие: " << partner.trustRating() << "/10\n";
    }
    return true;
}

bool printProductsList(MuseumContext& context) {
    const auto& inventory = context.museum.shop().inventory();
    if (inventory.empty()) {
        std::cout << "Ассортимент сувенирного магазина пуст.\n";
        return false;
    }
    std::cout << "\nТовары в сувенирном магазине:\n";
    for (const auto& item : inventory) {
        std::cout << "  - SKU: " << item.sku() << " | " << item.name()
                  << " | Цена: " << item.price().convertToRub() << " RUB"
                  << " | Остаток: " << item.stockQuantity() << " шт.\n";
    }
    return true;
}

museum::Visitor* findVisitorById(MuseumContext& context, const std::string& visitorId) {
    for (auto& visitor : context.visitors) {
        if (visitor.visitorId() == visitorId) {
            return &visitor;
        }
    }
    return nullptr;
}

museum::AudioGuide* findAudioGuideById(MuseumContext& context, const std::string& deviceId) {
    for (auto& guide : context.audioGuides) {
        if (guide.deviceId() == deviceId) {
            return &guide;
        }
    }
    return nullptr;
}

const museum::PartnerMuseum* findPartnerById(const MuseumContext& context, const std::string& partnerId) {
    for (const auto& partner : context.partners) {
        if (partner.institutionId() == partnerId) {
            return &partner;
        }
    }
    return nullptr;
}

void setupHallsAndExhibits(MuseumContext& context) {
    museum::ExhibitionHall hall1(
        "H-01", "Зал классической живописи", kHall1Floor, kHall1Capacity,
        museum::ClimateSensor("SNS-H01", "Hall 1", kHallMinTempC, kHallMaxTempC,
                              kHallMinHumidityPct, kHallMaxHumidityPct));
    hall1.addDisplayCase(museum::DisplayCase("DC-01", true, true, museum::Dimensions(180.0, 180.0, 80.0, 120.0)));

    museum::ExhibitionHall hall2(
        "H-02", "Зал скульптуры и древностей", kHall2Floor, kHall2Capacity,
        museum::ClimateSensor("SNS-H02", "Hall 2", kHallMinTempC, kHallMaxTempC,
                              kHallMinHumidityPct, kHallMaxHumidityPct));
    hall2.addDisplayCase(museum::DisplayCase("DC-02", false, true, museum::Dimensions(120.0, 150.0, 120.0, 400.0)));

    context.museum.addHall(hall1);
    context.museum.addHall(hall2);

    auto painting = std::make_shared<museum::Painting>(
        "EX-001", "Утро в сосновом лесу", 1889, museum::Money(15000000.0),
        museum::Dimensions(139.0, 213.0, 8.0, 22.0),
        museum::Material("Oil on canvas", 3, 20.0, 50.0),
        museum::HistoricalPeriod("Late Realism", 1850, 1910, "Russia"),
        museum::Author("Иван Шишкин", 1832, 1898, "Russian", "Landscape painter"),
        museum::ProvenanceRecord("1898-05-12", "Pavel Tretyakov", "Purchase", true, "DOC-1898-01"),
        museum::ConditionReport("2026-01-15", "Smirnova", 9, "Excellent varnish", false),
        "oil", "linen", true);

    auto sculpture = std::make_shared<museum::Sculpture>(
        "EX-002", "Мраморный торс", 120, museum::Money(8500000.0),
        museum::Dimensions(85.0, 165.0, 70.0, 260.0),
        museum::Material("Marble", 2, 20.0, 48.0),
        museum::HistoricalPeriod("Roman Empire", -27, 476, "Mediterranean"),
        museum::Author("Неизвестный мастер", 70, 130, "Roman", "Imperial workshop"),
        museum::ProvenanceRecord("1924-09-01", "Private Collection", "Donation", true, "DOC-1924-11"),
        museum::ConditionReport("2026-02-01", "Petrov", 8, "Stable marble", false),
        true, false, "Direct carving");

    auto artifact = std::make_shared<museum::Artifact>(
        "EX-003", "Скифская фибула", -420, museum::Money(4200000.0),
        museum::Dimensions(14.0, 9.0, 4.0, 0.35),
        museum::Material("Gold", 4, 19.0, 44.0),
        museum::HistoricalPeriod("Scythian Era", -700, -200, "Black Sea Steppe"),
        museum::Author("Мастер Куль-Обы", -460, -400, "Scythian", "Goldsmith"),
        museum::ProvenanceRecord("1975-07-20", "Excavation Expedition", "Field Find", true, "DOC-1975-09"),
        museum::ConditionReport("2026-02-10", "Volkova", 5, "Minor clasp deformation", true),
        "Kul-Oba", "Scythian", true);

    context.museum.registerExhibit(painting);
    context.museum.registerExhibit(sculpture);
    context.museum.registerExhibit(artifact);
    context.museum.placeExhibitInHall("EX-001", "H-01");
    context.museum.placeExhibitInHall("EX-002", "H-02");

    museum::Exhibition mainShow("EXH-01", "Шедевры веков", "Классика и античность",
                               kDefaultExhibitionStart, kDefaultExhibitionEnd);
    mainShow.assignHall(hall1);
    mainShow.assignHall(hall2);
    mainShow.addFeaturedExhibit(*painting);
    mainShow.addFeaturedExhibit(*sculpture);
    context.museum.openNewExhibition(std::move(mainShow));

    context.policies.emplace_back("POL-2026", "МузейСтрах",
                                  museum::Money(40000000.0), museum::Money(120000.0));
    context.policies.back().addCoveredExhibit(*painting);
    context.policies.back().addCoveredExhibit(*sculpture);
}

void setupVisitorsAndPartners(MuseumContext& context) {
    museum::Visitor v1("VIS-01", "Анна Соколова",
                       museum::ContactInfo("anna@example.com", "+79991112233"));
    v1.linkMembership(museum::MembershipCard("CARD-100", "Gold",
                                             kGoldDiscountPercent, kCardExpiryYear, true));
    museum::Visitor v2("VIS-02", "Дмитрий Орлов",
                       museum::ContactInfo("dmitry@example.com", "+79994445566"));
    context.visitors.push_back(std::move(v1));
    context.visitors.push_back(std::move(v2));

    context.audioGuides.emplace_back("AG-01", "RU", 95);
    context.audioGuides.emplace_back("AG-02", "EN", 15);

    context.partners.emplace_back(
        "PRT-01", "Государственный Эрмитаж",
        museum::Address("Russia", "Saint Petersburg", "Dvortsovaya Nab.", "34", "190000"),
        museum::ContactInfo("loans@hermitage.example", "+78127109079"), 9);
    context.partners.emplace_back(
        "PRT-02", "Локальная галерея",
        museum::Address("Russia", "Kazan", "Kremlin", "1", "420014"),
        museum::ContactInfo("info@localgallery.example", "+78432000001"), 5);
}

void setupStaffShopAndTours(MuseumContext& context) {
    context.museum.staff().hireEmployee(museum::Curator(
        "EMP-01", "Елена Морозова",
        museum::ContactInfo("elena@museum.ru", "+74951000001"),
        museum::Money(kCuratorSalaryRub), "Живопись XIX века"));
    context.museum.staff().hireEmployee(museum::Restorer(
        "EMP-02", "Алексей Волков",
        museum::ContactInfo("alexey@museum.ru", "+74951000002"),
        museum::Money(kRestorerSalaryRub), "Gold", 4));
    context.museum.staff().hireEmployee(museum::TourGuide(
        "EMP-03", "Мария Белова",
        museum::ContactInfo("maria@museum.ru", "+74951000003"),
        museum::Money(kGuideSalaryRub), {"RU", "EN"}, 4));
    context.museum.staff().hireEmployee(museum::SecurityGuard(
        "EMP-04", "Игорь Громов",
        museum::ContactInfo("igor@museum.ru", "+74951000004"),
        museum::Money(kGuardSalaryRub), 4));

    context.museum.shop().addProduct(
        museum::SouvenirItem("SKU-ALBUM", "Каталог шедевров", museum::Money(kAlbumPriceRub), kAlbumStock));
    context.museum.shop().addProduct(
        museum::SouvenirItem("SKU-MAGNET", "Магнит-репродукция", museum::Money(kMagnetPriceRub), kMagnetStock));

    museum::GuidedTour demoTour(
        "TR-01", "Обзорная экскурсия", "Мария Белова",
        museum::TimeSlot(context.todayDate, kTourStartHour, kTourStartHour + kTourDurationHours),
        "EXH-01", kDefaultTourMaxGroup);
    context.museum.scheduleVisitorTour(demoTour, context.visitors.front());
}

MuseumContext createDefaultContext() {
    museum::Address address("Russia", "Moscow", "Volkhonka", "12", "119019");
    museum::ClimateSensor vaultSensor("SNS-VAULT", "Main Vault", 17.0, 21.0, 42.0, 52.0);
    museum::StorageVault vault("VLT-01", kVaultCapacityRacks, vaultSensor);
    vault.addRack(museum::StorageRack("RCK-A1", "A", 1200.0));

    museum::SecuritySystem security("SEC-MAIN");
    security.registerZone(museum::SecurityZone("ZN-HALL", "Main Gallery", 1));
    security.registerZone(museum::SecurityZone("ZN-VAULT", "Storage Vault", 4));

    museum::Museum museum(
        "Государственный музей искусств",
        address,
        std::move(vault),
        std::move(security),
        museum::RestorationLab("LAB-01", kLabMaxConcurrentTasks),
        museum::TicketOffice("TKT-MAIN", museum::Money(kBaseTicketPriceRub)),
        museum::TourSchedule("SCH-2026"),
        museum::StaffDirectory("STF-01"),
        museum::BudgetAccount("ACC-01", "General Operations", museum::Money(kInitialBudgetRub)),
        museum::MuseumShop("SHP-01"));

    MuseumContext context{
        kCurrentDate,
        kCurrentYear,
        std::move(museum),
        {},
        {},
        {},
        {},
        kInitialExhibitNumber,
        kInitialExhibitionNumber,
        kInitialVisitorNumber,
        kInitialEmployeeNumber,
        kInitialTourNumber,
        kInitialTaskNumber,
        kInitialLoanNumber,
        kInitialDonationNumber,
        kInitialFeedbackNumber,
        kInitialReportNumber
    };
    setupHallsAndExhibits(context);
    setupVisitorsAndPartners(context);
    setupStaffShopAndTours(context);
    return context;
}

void registerExhibitInteractive(MuseumContext& context) {
    int kind = readInt("Тип экспоната (1 - Картина, 2 - Скульптура, 3 - Артефакт): ");
    if (kind < 1 || kind > 3) {
        std::cout << "Неизвестный тип экспоната.\n";
        return;
    }
    std::string id = "EX-00" + std::to_string(context.nextExhibitNumber++);
    std::string title = readLine("Название экспоната: ");
    int year = readInt("Год создания: ");
    double valueRub = readDouble("Оценочная стоимость (RUB): ");
    std::string authorName = readLine("Автор / мастер: ");
    std::string materialName = readLine("Материал: ");

    museum::Dimensions dims(kDefaultExhibitWidthCm, kDefaultExhibitHeightCm,
                            kDefaultExhibitDepthCm, kDefaultExhibitWeightKg);
    museum::Material material(materialName, kDefaultMaterialFragility, 20.0, 50.0);
    museum::HistoricalPeriod period("Classic Era", 1500, 1950, "Europe");
    museum::Author author(authorName, 1800, 1880, "Unknown", "Museum registry entry");
    museum::ProvenanceRecord provenance(context.todayDate, "Private Donor", "Acquisition", true, "DOC-" + id);
    museum::ConditionReport condition(context.todayDate, "Хранитель", kDefaultConditionScore,
                                      "Принят в коллекцию", false);

    std::shared_ptr<museum::Exhibit> exhibit;
    if (kind == 1) {
        std::string medium = readLine("Техника (например, oil): ");
        exhibit = std::make_shared<museum::Painting>(
            id, title, year, museum::Money(valueRub), dims, material, period, author,
            provenance, condition, medium, "linen", true);
    } else if (kind == 2) {
        std::string technique = readLine("Техника резьбы/литья: ");
        exhibit = std::make_shared<museum::Sculpture>(
            id, title, year, museum::Money(valueRub), dims, material, period, author,
            provenance, condition, true, false, technique);
    } else {
        std::string site = readLine("Место раскопок: ");
        exhibit = std::make_shared<museum::Artifact>(
            id, title, year, museum::Money(valueRub), dims, material, period, author,
            provenance, condition, site, "Ancient", true);
    }

    context.museum.registerExhibit(exhibit);
    std::cout << "Экспонат '" << title << "' зарегистрирован (присвоен ID: " << id << ").\n";
}

void placeExhibitInHallInteractive(MuseumContext& context) {
    if (!printExhibitsList(context) || !printHallsList(context)) {
        return;
    }
    std::string exhibitId = readLine("Введите ID экспоната из списка выше: ");
    std::string hallId = readLine("Введите ID зала из списка выше: ");
    context.museum.placeExhibitInHall(exhibitId, hallId);
    std::cout << "Экспонат " << exhibitId << " размещён в зале " << hallId << ".\n";
}

void registerVisitorInteractive(MuseumContext& context) {
    std::string visitorId = "VIS-0" + std::to_string(context.nextVisitorNumber++);
    std::string fullName = readLine("ФИО посетителя: ");
    std::string email = readLine("Email (формат name@domain.com): ");
    std::string phone = readLine("Телефон (мин. 7 цифр, например +79991234567): ");

    museum::ContactInfo contact(email, phone);
    if (!contact.validateEmail() || !contact.validatePhone()) {
        std::cout << "Предупреждение: проверьте формат email или телефона.\n";
    }

    museum::Visitor visitor(visitorId, fullName, contact);
    int hasCard = readInt("Оформить членскую карту Gold со скидкой 25%? (1 - Да, 0 - Нет): ");
    if (hasCard == 1) {
        visitor.linkMembership(museum::MembershipCard(
            "CARD-" + visitorId, "Gold", kGoldDiscountPercent, kCardExpiryYear, true));
    }

    context.visitors.push_back(std::move(visitor));
    std::cout << "Посетитель " << fullName << " зарегистрирован (присвоен ID: " << visitorId << ").\n";
}

void openExhibitionInteractive(MuseumContext& context) {
    if (!printHallsList(context)) {
        return;
    }
    std::string title = readLine("Название выставки: ");
    std::string theme = readLine("Тематика: ");
    std::string hallId = readLine("Введите ID зала из списка выше: ");

    const museum::ExhibitionHall* selectedHall = nullptr;
    for (const auto& hall : context.museum.halls()) {
        if (hall.hallId() == hallId) {
            selectedHall = &hall;
            break;
        }
    }
    if (selectedHall == nullptr) {
        std::cout << "Зал " << hallId << " не найден.\n";
        return;
    }

    std::string exhibitionId = "EXH-0" + std::to_string(context.nextExhibitionNumber++);
    museum::Exhibition exhibition(exhibitionId, title, theme,
                                  kDefaultExhibitionStart, kDefaultExhibitionEnd);
    exhibition.assignHall(*selectedHall);
    context.museum.openNewExhibition(std::move(exhibition));
    std::cout << "Выставка '" << title << "' открыта (присвоен ID: " << exhibitionId << ").\n";
}

void sellTicketInteractive(MuseumContext& context) {
    if (!printVisitorsList(context) || !printExhibitionsList(context)) {
        return;
    }
    std::string visitorId = readLine("Введите ID посетителя из списка выше: ");
    museum::Visitor* visitor = findVisitorById(context, visitorId);
    if (visitor == nullptr) {
        std::cout << "Посетитель с ID " << visitorId << " не найден.\n";
        return;
    }
    std::string exhibitionId = readLine("Введите ID выставки из списка выше: ");
    museum::Ticket ticket = context.museum.sellVisitorTicket(
        *visitor, exhibitionId, context.todayDate, context.currentYear);
    std::cout << "Билет оформлен: " << ticket.ticketId()
              << " | Стоимость: " << ticket.price().convertToRub() << " RUB\n";
}

void scheduleTourInteractive(MuseumContext& context) {
    if (!printVisitorsList(context) || !printExhibitionsList(context)) {
        return;
    }
    std::string visitorId = readLine("Введите ID посетителя из списка выше: ");
    museum::Visitor* visitor = findVisitorById(context, visitorId);
    if (visitor == nullptr) {
        std::cout << "Посетитель с ID " << visitorId << " не найден.\n";
        return;
    }
    std::string exhibitionId = readLine("Введите ID выставки из списка выше: ");
    std::string title = readLine("Название экскурсии: ");
    std::string guideName = readLine("Имя гида (например, Мария Белова): ");
    int startHour = readInt("Час начала (0-21): ");

    std::string tourId = "TR-0" + std::to_string(context.nextTourNumber++);
    museum::TimeSlot slot(context.todayDate, startHour, startHour + kTourDurationHours);
    museum::GuidedTour tour(tourId, title, guideName, slot, exhibitionId, kDefaultTourMaxGroup);
    context.museum.scheduleVisitorTour(tour, *visitor);
    std::cout << "Посетитель записан на экскурсию '" << title
              << "' (ID: " << tourId << "). Свободных мест: " << tour.availableSeats() << "\n";
}

void manageAudioGuidesInteractive(MuseumContext& context) {
    if (!printAudioGuidesList(context)) {
        return;
    }
    int action = readInt("Выберите действие (1 - Выдать, 2 - Вернуть, 3 - Зарядить): ");
    std::string deviceId = readLine("Введите ID аудиогида: ");
    museum::AudioGuide* guide = findAudioGuideById(context, deviceId);
    if (guide == nullptr) {
        std::cout << "Аудиогид " << deviceId << " не найден.\n";
        return;
    }
    if (action == 1) {
        if (!printVisitorsList(context)) {
            return;
        }
        std::string visitorId = readLine("Введите ID посетителя: ");
        museum::Visitor* visitor = findVisitorById(context, visitorId);
        if (visitor == nullptr) {
            std::cout << "Посетитель " << visitorId << " не найден.\n";
            return;
        }
        guide->assignToVisitor(*visitor);
        std::cout << "Аудиогид " << deviceId << " выдан посетителю " << visitor->fullName() << ".\n";
    } else if (action == 2) {
        guide->returnDevice(kDefaultBatteryUsed);
        std::cout << "Аудиогид возвращён. Остаток заряда: " << guide->batteryPercent() << "%\n";
    } else if (action == 3) {
        guide->recharge();
        std::cout << "Аудиогид " << deviceId << " заряжен до 100%.\n";
    } else {
        std::cout << "Неизвестное действие.\n";
    }
}

void requestRestorationInteractive(MuseumContext& context) {
    if (!printExhibitsList(context)) {
        return;
    }
    std::string exhibitId = readLine("Введите ID экспоната для реставрации: ");
    std::string restorerName = readLine("Имя реставратора (например, Алексей Волков): ");
    std::string description = readLine("Описание работ: ");
    double costRub = readDouble("Бюджет реставрации (RUB): ");

    std::string taskId = "TASK-" + std::to_string(context.nextTaskNumber++);
    context.museum.requestRestoration(
        taskId, exhibitId, restorerName, description,
        kRestorationTargetScore, museum::Money(costRub));
    std::cout << "Задание на реставрацию " << taskId << " принято в лабораторию.\n";
}

void createLoanInteractive(MuseumContext& context) {
    if (!printExhibitsList(context) || !printPartnersList(context)) {
        return;
    }
    std::string exhibitId = readLine("Введите ID экспоната из списка выше: ");
    std::string partnerId = readLine("Введите ID музея-партнёра из списка выше: ");
    const museum::PartnerMuseum* partner = findPartnerById(context, partnerId);
    if (partner == nullptr) {
        std::cout << "Партнёр " << partnerId << " не найден.\n";
        return;
    }
    double insuredRub = readDouble("Страховая сумма (RUB): ");
    std::string endDate = readLine("Дата возврата (YYYY-MM-DD): ");

    std::string loanId = "LN-0" + std::to_string(context.nextLoanNumber++);
    museum::LoanAgreement agreement(loanId, exhibitId, *partner, true,
                                    context.todayDate, endDate, museum::Money(insuredRub));
    context.museum.processLoan(std::move(agreement));
    std::cout << "Договор займа " << loanId << " одобрен.\n";
}

void hireEmployeeInteractive(MuseumContext& context) {
    std::string empId = "EMP-0" + std::to_string(context.nextEmployeeNumber++);
    std::string fullName = readLine("ФИО сотрудника: ");
    std::string role = readLine("Должность (Curator / Restorer / TourGuide / Archivist): ");
    std::string email = readLine("Email: ");
    std::string phone = readLine("Телефон: ");

    museum::Employee employee(empId, fullName, role, museum::ContactInfo(email, phone),
                              museum::Money(kNewStaffSalaryRub));
    context.museum.staff().hireEmployee(employee);
    std::cout << "Сотрудник нанят (присвоен ID: " << empId << ").\n";
}

void manageStaffInteractive(MuseumContext& context) {
    printEmployeesList(context);
    int action = readInt("Выберите действие (1 - Нанять сотрудника, 2 - Уволить сотрудника): ");
    if (action == 1) {
        hireEmployeeInteractive(context);
    } else if (action == 2) {
        if (context.museum.staff().employees().empty()) {
            return;
        }
        std::string empId = readLine("Введите ID сотрудника из списка выше для увольнения: ");
        context.museum.staff().dismissEmployee(empId);
        std::cout << "Сотрудник " << empId << " уволен.\n";
    } else {
        std::cout << "Неизвестное действие.\n";
    }
}

void shopAndDonationsInteractive(MuseumContext& context) {
    int action = readInt("Выберите действие (1 - Купить сувенир, 2 - Принять пожертвование, 3 - Оставить отзыв): ");
    if (action == 1) {
        if (!printProductsList(context)) {
            return;
        }
        std::string sku = readLine("Введите SKU товара из списка выше: ");
        int quantity = readInt("Количество: ");
        museum::Money paid = context.museum.shop().purchaseItem(sku, quantity);
        context.museum.budget().deposit(paid);
        std::cout << "Покупка оформлена на сумму: " << paid.convertToRub() << " RUB\n";
    } else if (action == 2) {
        std::string donor = readLine("Имя мецената / организации: ");
        double amountRub = readDouble("Сумма пожертвования (RUB): ");
        std::string purpose = readLine("Назначение (например, General): ");
        std::string donationId = "DON-" + std::to_string(context.nextDonationNumber++);
        museum::Donation donation(donationId, donor, museum::Money(amountRub), purpose, context.todayDate);
        context.museum.addDonation(donation);
        std::cout << donation.formatReceipt() << "\n";
    } else if (action == 3) {
        if (!printVisitorsList(context) || !printExhibitionsList(context)) {
            return;
        }
        std::string visitorId = readLine("ID посетителя: ");
        std::string exhibitionId = readLine("ID выставки: ");
        int rating = readInt("Оценка (1-5): ");
        std::string comment = readLine("Комментарий: ");
        std::string fbId = "FB-" + std::to_string(context.nextFeedbackNumber++);
        context.museum.addFeedback(museum::VisitorFeedback(fbId, visitorId, exhibitionId, rating, comment));
        std::cout << "Отзыв " << fbId << " сохранён.\n";
    } else {
        std::cout << "Неизвестное действие.\n";
    }
}

void showReportsInteractive(MuseumContext& context) {
    std::string reportId = "RPT-" + std::to_string(context.nextReportNumber++);
    museum::AnalyticsReport report = context.museum.generateAnalyticsReport(reportId);

    std::cout << "\n=== ОТЧЁТ ПО МУЗЕЮ: " << context.museum.name() << " ===\n"
              << "Адрес: " << context.museum.address().formatFullAddress() << "\n"
              << "Экспонатов: " << context.museum.exhibits().size()
              << " | Залов: " << context.museum.halls().size()
              << " | Выставок: " << context.museum.exhibitions().size() << "\n"
              << "Посетителей в базе: " << context.visitors.size()
              << " | Продано билетов: " << context.museum.ticketOffice().soldTickets().size()
              << " | Запланировано экскурсий: " << context.museum.tourSchedule().tours().size() << "\n"
              << "Бюджет музея: " << context.museum.budget().balance().convertToRub() << " RUB"
              << " | ФОТ/мес: " << context.museum.staff().calculateMonthlyPayroll().convertToRub() << " RUB\n"
              << "Задач в реставрации: " << context.museum.restorationLab().activeTasks().size()
              << " | Активных займов: " << context.museum.loans().size()
              << " | Страховых полисов: " << context.policies.size() << "\n"
              << report.generateExecutiveSummary() << "\n";
}

void runDemoScenario(MuseumContext& context) {
    std::string visitorId = "VIS-0" + std::to_string(context.nextVisitorNumber++);
    museum::Visitor demoVisitor(visitorId, "Ирина Кузнецова",
                                museum::ContactInfo("irina@example.com", "+79995556677"));
    demoVisitor.linkMembership(museum::MembershipCard(
        "CARD-" + visitorId, "Gold", kGoldDiscountPercent, kCardExpiryYear, true));

    museum::Ticket ticket = context.museum.sellVisitorTicket(
        demoVisitor, "EXH-01", context.todayDate, context.currentYear);

    const int tourNum = context.nextTourNumber++;
    std::string tourId = "TR-0" + std::to_string(tourNum);
    std::string demoTourDate = "2026-12-" + std::to_string(10 + (tourNum % 20));
    museum::GuidedTour demoTour(
        tourId, "Демо-экскурсия по классике", "Мария Белова",
        museum::TimeSlot(demoTourDate, kTourStartHour, kTourStartHour + 1),
        "EXH-01", kDefaultTourMaxGroup);
    context.museum.scheduleVisitorTour(demoTour, demoVisitor);
    context.visitors.push_back(std::move(demoVisitor));

    museum::Money sale = context.museum.shop().purchaseItem("SKU-MAGNET", 1);
    context.museum.budget().deposit(sale);

    std::string donationId = "DON-" + std::to_string(context.nextDonationNumber++);
    context.museum.addDonation(museum::Donation(
        donationId, "Фонд культуры", museum::Money(kDemoDonationRub), "General", context.todayDate));

    std::string fbId = "FB-" + std::to_string(context.nextFeedbackNumber++);
    context.museum.addFeedback(museum::VisitorFeedback(
        fbId, visitorId, "EXH-01", kDemoFeedbackRating, "Отличная экспозиция и сервис"));

    std::string demoExhibitId = "EX-00" + std::to_string(context.nextExhibitNumber++);
    auto demoExhibit = std::make_shared<museum::Painting>(
        demoExhibitId, "Демо-этюд", 1905, museum::Money(kDemoExhibitValueRub),
        museum::Dimensions(kDefaultExhibitWidthCm, kDefaultExhibitHeightCm,
                           kDefaultExhibitDepthCm, kDefaultExhibitWeightKg),
        museum::Material("Oil", kDefaultMaterialFragility, 20.0, 50.0),
        museum::HistoricalPeriod("Modern", 1900, 1950, "Russia"),
        museum::Author("Демо Мастер", 1870, 1930, "Russian", "Studio artist"),
        museum::ProvenanceRecord(context.todayDate, "Private Collection", "Purchase", true, "DOC-" + demoExhibitId),
        museum::ConditionReport(context.todayDate, "Smirnova", kDefaultConditionScore, "Good state", false),
        "oil", "canvas", true);
    context.museum.registerExhibit(demoExhibit);

    std::string loanId = "LN-0" + std::to_string(context.nextLoanNumber++);
    museum::LoanAgreement loan(loanId, demoExhibitId, context.partners.front(), true,
                               context.todayDate, "2027-02-01", museum::Money(kDemoLoanInsuranceRub));
    context.museum.processLoan(std::move(loan));

    if (context.museum.findExhibit("EX-003")->status() == museum::ExhibitStatus::InStorage) {
        std::string taskId = "TASK-" + std::to_string(context.nextTaskNumber++);
        context.museum.requestRestoration(
            taskId, "EX-003", "Алексей Волков", "Укрепление золотой фибулы",
            kRestorationTargetScore, museum::Money(kDefaultRestorationCostRub));
    }

    std::cout << "Демо-сценарий успешно выполнен для посетителя ID " << visitorId
              << " (Ирина Кузнецова), билет " << ticket.ticketId()
              << ", заём " << loanId << "!\n";
    showReportsInteractive(context);
}

void printMenu() {
    std::cout << "\n=== МУЗЕЙ (CLI-МЕНЮ) ===\n"
              << "1. Зарегистрировать новый экспонат\n"
              << "2. Разместить экспонат в выставочном зале\n"
              << "3. Зарегистрировать посетителя (с членской картой)\n"
              << "4. Открыть новую выставку\n"
              << "5. Продать билет на выставку\n"
              << "6. Записать посетителя на экскурсию\n"
              << "7. Выдать / вернуть / зарядить аудиогид\n"
              << "8. Отправить экспонат на реставрацию\n"
              << "9. Оформить межмузейный заём экспоната\n"
              << "10. Управление персоналом (нанять / уволить)\n"
              << "11. Сувенирный магазин, пожертвования и отзывы\n"
              << "12. Сформировать аналитический отчёт музея\n"
              << "13. Запустить автоматический демо-сценарий\n"
              << "0. Выход\n";
}

bool executeChoice(int choice, MuseumContext& context) {
    switch (choice) {
        case 1: registerExhibitInteractive(context); return true;
        case 2: placeExhibitInHallInteractive(context); return true;
        case 3: registerVisitorInteractive(context); return true;
        case 4: openExhibitionInteractive(context); return true;
        case 5: sellTicketInteractive(context); return true;
        case 6: scheduleTourInteractive(context); return true;
        case 7: manageAudioGuidesInteractive(context); return true;
        case 8: requestRestorationInteractive(context); return true;
        case 9: createLoanInteractive(context); return true;
        case 10: manageStaffInteractive(context); return true;
        case 11: shopAndDonationsInteractive(context); return true;
        case 12: showReportsInteractive(context); return true;
        case 13: runDemoScenario(context); return true;
        case 0: return false;
        default:
            std::cout << "Неизвестный пункт меню.\n";
            return true;
    }
}

} // namespace

int main() {
    MuseumContext context = createDefaultContext();
    std::cout << std::fixed << std::setprecision(2);
    bool running = true;
    while (running) {
        printMenu();
        int choice = readInt("Выберите действие: ");
        if (std::cin.eof()) {
            break;
        }
        try {
            running = executeChoice(choice, context);
        } catch (const museum::MuseumException& error) {
            std::cout << "[Ошибка домена]: " << error.formatDetailedMessage() << "\n";
        } catch (const std::exception& error) {
            std::cout << "[Ошибка]: " << error.what() << "\n";
        }
    }
    return 0;
}
