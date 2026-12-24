#include "inc/natives.h"
#include "inc/types.h"
#include "inc/enums.h"
#include "inc/main.h"
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <cmath>

// ==================== SAFE NATIVE WRAPPERS ====================
void SafeAddTextComponent(const char* text) {
    nativeInit(0x6C188BE134E074AA);
    nativePush(text);
    nativeCall();
}

void SafeDrawRect(float x, float y, float w, float h, int r, int g, int b, int a) {
    nativeInit(0x3A618A217E5154F0);
    nativePush(x);
    nativePush(y);
    nativePush(w);
    nativePush(h);
    nativePush(r);
    nativePush(g);
    nativePush(b);
    nativePush(a);
    nativePush(0);
    nativeCall();
}

void SafeDrawMarker(int type, float x, float y, float z, float scaleX, float scaleY, float scaleZ, int r, int g, int b, int a) {
    nativeInit(0x28477EC23D892089);
    nativePush(type);
    nativePush(x);
    nativePush(y);
    nativePush(z);
    nativePush(0.0f);
    nativePush(0.0f);
    nativePush(0.0f);
    nativePush(0.0f);
    nativePush(0.0f);
    nativePush(0.0f);
    nativePush(scaleX);
    nativePush(scaleY);
    nativePush(scaleZ);
    nativePush(r);
    nativePush(g);
    nativePush(b);
    nativePush(a);
    nativePush(0);
    nativePush(1);
    nativePush(2);
    nativePush(0);
    nativePush(0);
    nativePush(0);
    nativePush(0);
    nativeCall();
}

bool SafeIsEntityDead(Entity ent) {
    nativeInit(0x5F9532F3B5CC2551);
    nativePush(ent);
    nativePush(0);
    return *reinterpret_cast<BOOL*>(nativeCall()) != 0;
}

const char* SafeGetPlateText(Vehicle veh) {
    nativeInit(0x7CE1CCB9B293020E);
    nativePush(veh);
    return *reinterpret_cast<const char**>(nativeCall());
}

void SafeSetVehicleOnGround(Vehicle veh) {
    nativeInit(0x49733E92263139D1);
    nativePush(veh);
    nativePush(5.0f);
    nativeCall();
}

float SafeGetModelMaxSpeed(Hash model) {
    nativeInit(0x53AF99BAA671CA47);
    nativePush(model);
    return *reinterpret_cast<float*>(nativeCall());
}

float SafeGetModelAcceleration(Hash model) {
    nativeInit(0x8C044C5C84505B6A);
    nativePush(model);
    return *reinterpret_cast<float*>(nativeCall());
}

float SafeGetModelMaxBraking(Hash model) {
    nativeInit(0xDC53FD41B4ED944C);
    nativePush(model);
    return *reinterpret_cast<float*>(nativeCall());
}

void SyncEntityOverNetwork(Entity ent) {
    if (!ENTITY::DOES_ENTITY_EXIST(ent)) return;
    NETWORK::NETWORK_REGISTER_ENTITY_AS_NETWORKED(ent);
    int netId = NETWORK::VEH_TO_NET(ent);
    if (NETWORK::NETWORK_DOES_NETWORK_ID_EXIST(netId)) {
        NETWORK::SET_NETWORK_ID_EXISTS_ON_ALL_MACHINES(netId, true);
        NETWORK::SET_NETWORK_ID_CAN_MIGRATE(netId, true);
    }
}

void RequestControlOfEntity(Entity ent) {
    if (!ENTITY::DOES_ENTITY_EXIST(ent)) return;
    NETWORK::NETWORK_REQUEST_CONTROL_OF_ENTITY(ent);
    int tries = 0;
    while (!NETWORK::NETWORK_HAS_CONTROL_OF_ENTITY(ent) && tries < 30) {
        NETWORK::NETWORK_REQUEST_CONTROL_OF_ENTITY(ent);
        WAIT(10);
        tries++;
    }
}
// ==================== DATA STRUCTURES ====================
struct CarData {
    std::string name;
    std::string modelName;
    int price;
    int category; // 0 = Super/Racing, 1 = Sports, 2 = SUV/Offroad, 3 = Muscle/Sedan/Bikes
};

struct CarMods {
    int primaryColor = 4;    // Default Silver (Metallic Silver = 4)
    int secondaryColor = 4;  // Default Silver
    int pearlColor = 5;
    int wheelColor = 156;
    bool hasCustomPrimaryRGB = false;
    int customR1 = 192, customG1 = 192, customB1 = 192;
    bool hasCustomSecondaryRGB = false;
    int customR2 = 192, customG2 = 192, customB2 = 192;
    int windowTint = -1;
    int wheelType = 0;
    int spoiler = -1;
    int frontBumper = -1;
    int rearBumper = -1;
    int sideSkirt = -1;
    int exhaust = -1;
    int hood = -1;
    int engine = -1;
    int brakes = -1;
    int transmission = -1;
    int suspension = -1;
    int armor = -1;
    bool turbo = false;
    bool xenon = false;
};

struct OwnedCar {
    std::string modelName;
    std::string displayName;
    int purchasePrice;
    int listedPrice;
    bool isListedForSale;
    CarMods mods;
};

struct OnlineListing {
    Vehicle vehHandle;
    std::string modelName;
    std::string displayName;
    int price;
    int topSpeedMPH;
    int accelPct;
    int brakingPct;
    std::string tuningSummary;
    CarMods mods;
};

struct ParkingLocation {
    Vector3 markerPos;
    Vector3 spawnPos;
    float heading;
};

struct MarketDisplaySlot {
    Vector3 pos;
    float heading;
};
// ==================== FULL GAME DEALERSHIP CATALOG (HIGHER PRICES) ====================
std::vector<CarData> dealershipCars = {
    // CATEGORY 0: SUPER & RACING
    {"Truffade Adder", "adder", 2600000, 0},
    {"Pegassi Zentorno", "zentorno", 2200000, 0},
    {"Progen T20", "t20", 3100000, 0},
    {"Pegassi Osiris", "osiris", 2850000, 0},
    {"Grotti X80 Proto", "prototipo", 3800000, 0},
    {"Pfister 811", "pfister811", 2400000, 0},
    {"Overflod Entity XF", "entityxf", 2100000, 0},
    {"Grotti Turismo R", "turismor", 1950000, 0},
    {"Dewbauchee Vagner", "vagner", 3300000, 0},
    {"Benefactor Krieger", "krieger", 4350000, 0},
    {"Progen Emerus", "emerus", 4200000, 0},
    {"Principe Deveste Eight", "deveste", 3500000, 0},
    {"Truffade Thrax", "thrax", 3950000, 0},
    {"Pegassi Tezeract", "tezeract", 4500000, 0},
    {"Overflod Autarch", "autarch", 2950000, 0},
    {"Pegassi Tempesta", "tempesta", 2300000, 0},
    {"Grotti Visione", "visione", 3200000, 0},
    {"Vapid FMJ", "fmj", 2700000, 0},
    {"Annis RE-7B", "le7b", 3600000, 0},
    {"Emperor ETR1", "sheava", 2900000, 0},
    {"Pegassi Infernus", "infernus", 1650000, 0},
    {"Vapid Bullet", "bullet", 1550000, 0},
    {"Coil Voltic", "voltic", 1400000, 0},
    {"Grotti Cheetah", "cheetah", 1850000, 0},

    // CATEGORY 1: SPORTS & TUNERS
    {"Ocelot Pariah", "pariah", 1100000, 1},
    {"Grotti Itali GTO", "italigto", 1150000, 1},
    {"Bravado Banshee 900R", "banshee2", 850000, 1},
    {"Karin Sultan RS", "sultanrs", 790000, 1},
    {"Annis Elegy Retro", "elegy", 750000, 1},
    {"Annis Elegy RH8", "elegy2", 520000, 1},
    {"Obey 9F Cabrio", "ninef2", 610000, 1},
    {"Pfister Comet SR", "comet5", 890000, 1},
    {"Pfister Comet", "comet2", 490000, 1},
    {"Dewbauchee Massacro", "massacro", 680000, 1},
    {"Dinka Jester", "jester", 650000, 1},
    {"Grotti Carbonizzare", "carbonizzare", 620000, 1},
    {"Invetero Coquette", "coquette", 580000, 1},
    {"Benefactor Feltzer", "feltzer2", 550000, 1},
    {"Benefactor Schwartzer", "schwarzer", 460000, 1},
    {"Ubermacht Sentinel XS", "sentinel2", 410000, 1},
    {"Lampadati Furore GT", "furoregt", 710000, 1},
    {"Maibatsu Penumbra", "penumbra", 380000, 1},
    {"Karin Futo", "futo", 320000, 1},
    {"Karin Kuruma", "kuruma", 540000, 1},
    {"Karin Kuruma (Armored)", "kuruma2", 1050000, 1},

    // CATEGORY 2: SUVs & OFF-ROAD
    {"Gallivanter Baller LE", "baller3", 480000, 2},
    {"Gallivanter Baller", "baller", 340000, 2},
    {"Benefactor Dubsta 6x6", "dubsta3", 780000, 2},
    {"Benefactor Dubsta", "dubsta", 390000, 2},
    {"Pegassi Toros", "toros", 920000, 2},
    {"Obey Rocoto", "rocoto", 360000, 2},
    {"Enus Huntley S", "huntley", 510000, 2},
    {"Ubermacht Rebla GTS", "rebla", 760000, 2},
    {"Vapid Contender", "contender", 580000, 2},
    {"Canis Kamacho", "kamacho", 640000, 2},
    {"Vapid Trophy Truck", "trophytruck", 720000, 2},
    {"Vapid Sandking XL", "sandking", 320000, 2},
    {"Canis Mesa", "mesa", 290000, 2},
    {"Karin Rebel", "rebel2", 280000, 2},
    {"BF Bifta", "bifta", 310000, 2},
    {"Coil Brawler", "brawler", 670000, 2},
    {"HVY Nightshark", "nightshark", 1150000, 2},
    {"HVY Insurgent", "insurgent2", 1250000, 2},

    // CATEGORY 3: MUSCLE, SEDANS, CLASSICS & BIKES
    {"Vapid Dominator GTX", "dominator3", 610000, 3},
    {"Vapid Dominator", "dominator", 310000, 3},
    {"Bravado Gauntlet Hellfire", "gauntlet4", 690000, 3},
    {"Bravado Gauntlet", "gauntlet", 290000, 3},
    {"Imponte Duke O'Death", "dukes2", 780000, 3},
    {"Imponte Ruiner", "ruiner", 240000, 3},
    {"Declasse Sabre Turbo", "sabregt", 270000, 3},
    {"Albany Buccaneer", "buccaneer", 230000, 3},
    {"Benefactor Schafter V12", "schafter3", 480000, 3},
    {"Obey Tailgater", "tailgater", 260000, 3},
    {"Ubermacht Oracle", "oracle2", 285000, 3},
    {"Enus Super Diamond", "superd", 520000, 3},
    {"Pegassi Bati 801", "bati", 210000, 3},
    {"Shitzu Hakuchou Drag", "hakuchou2", 560000, 3},
    {"Shitzu Hakuchou", "hakuchou", 380000, 3},
    {"Nagasaki Shotaro", "shotaro", 950000, 3},
    {"Dinka Double-T", "double", 190000, 3},
    {"Maibatsu Sanchez", "sanchez", 120000, 3}
};
// ==================== GLOBAL VARIABLES ====================
std::vector<OwnedCar> myOwnedCars;
Vehicle currentActivePersonalVeh = 0;
int currentActiveCarIdx = -1;
Vehicle myListedOnlineVeh = 0;
int myListedCarIndex = -1;
bool hasAutoRelistedOnJoin = false;

Vehicle previewVeh = 0;
std::string lastPreviewModel = "";
Hash pendingPreviewModelHash = 0;
int activeParkingIdx = 0;
int selectedCategory = 0;
std::vector<int> filteredCategoryIndices;
int customSellPrice = 0;

Vector3 dealershipPos = { -42.7f, -1097.5f, 26.4f };
Vector3 dealershipPreviewPos = { -44.2f, -1092.2f, 26.4f };
Vector3 dealershipRoadSpawn = { -31.5f, -1089.0f, 26.4f };

Vector3 onlineMarketPos = { -35.8f, -1101.8f, 26.4f };

std::vector<MarketDisplaySlot> onlineDisplaySlots = {
    { { -26.5f, -1104.0f, 26.4f }, 160.0f },
    { { -23.0f, -1105.5f, 26.4f }, 160.0f },
    { { -19.5f, -1107.0f, 26.4f }, 160.0f },
    { { -16.0f, -1108.5f, 26.4f }, 160.0f },
    { { -28.5f, -1111.0f, 26.4f }, 340.0f },
    { { -25.0f, -1112.5f, 26.4f }, 340.0f },
    { { -21.5f, -1114.0f, 26.4f }, 340.0f },
    { { -18.0f, -1115.5f, 26.4f }, 340.0f }
};

std::vector<ParkingLocation> parkingSpots = {
    { { -39.5f, -1115.8f, 26.4f },  { -45.8f, -1115.2f, 26.4f },  340.0f },
    { { 215.8f, -810.1f, 30.7f },   { 222.5f, -804.0f, 30.6f },   250.0f },
    { { -340.5f, 265.8f, 85.6f },   { -332.0f, 272.5f, 85.8f },   180.0f },
    { { -1184.3f, -1509.6f, 4.3f }, { -1178.0f, -1502.0f, 4.3f }, 125.0f },
    { { -728.5f, -63.2f, 41.7f },   { -722.0f, -58.0f, 41.7f },   210.0f },
    { { -1032.4f, -2730.5f, 20.1f },{ -1025.0f, -2724.0f, 20.0f },240.0f },
    { { 451.2f, -1018.5f, 28.4f },  { 445.0f, -1013.0f, 28.5f },  90.0f  },
    { { 305.4f, -1456.2f, 29.8f },  { 312.0f, -1450.0f, 29.8f },  320.0f },
    { { -542.8f, -210.5f, 37.6f },  { -536.0f, -204.0f, 37.6f },  30.0f  },
    { { 892.5f, -1035.4f, 35.1f },  { 885.0f, -1028.0f, 35.0f },  0.0f   },
    { { -1525.6f, -425.2f, 35.4f }, { -1518.0f, -418.0f, 35.4f }, 50.0f  },
    { { -3045.2f, 595.4f, 7.5f },   { -3038.0f, 602.0f, 7.5f },   290.0f },
    { { 1737.5f, 3710.2f, 34.1f },  { 1730.0f, 3716.0f, 34.1f },  20.0f  },
    { { 1965.4f, 3748.2f, 32.3f },  { 1958.0f, 3754.0f, 32.3f },  300.0f },
    { { -275.4f, 6225.8f, 31.4f },  { -268.0f, 6232.0f, 31.4f },  45.0f  }
};

enum MenuState {
    MENU_NONE,
    MENU_DEALERSHIP_CATS,
    MENU_DEALERSHIP_LIST,
    MENU_PARKING,
    MENU_ONLINE_MAIN,
    MENU_ONLINE_BUY,
    MENU_ONLINE_SELL
};

MenuState currentMenu = MENU_NONE;
int menuIndex = 0;
DWORD lastInputTime = 0;
DWORD lastModSyncTime = 0;
DWORD scriptStartTime = 0;
std::vector<OnlineListing> scannedOnlineCars;
// ==================== VEHICLE CUSTOMIZATION & COLOR CAPTURE / APPLY ====================
void CaptureVehicleMods(Vehicle veh, CarMods& m) {
    if (!ENTITY::DOES_ENTITY_EXIST(veh)) return;
    VEHICLE::SET_VEHICLE_MOD_KIT(veh, 0);
    VEHICLE::GET_VEHICLE_COLOURS(veh, &m.primaryColor, &m.secondaryColor);
    VEHICLE::GET_VEHICLE_EXTRA_COLOURS(veh, &m.pearlColor, &m.wheelColor);

    m.hasCustomPrimaryRGB = VEHICLE::GET_IS_VEHICLE_PRIMARY_COLOUR_CUSTOM(veh) != 0;
    if (m.hasCustomPrimaryRGB) {
        VEHICLE::GET_VEHICLE_CUSTOM_PRIMARY_COLOUR(veh, &m.customR1, &m.customG1, &m.customB1);
    }
    m.hasCustomSecondaryRGB = VEHICLE::GET_IS_VEHICLE_SECONDARY_COLOUR_CUSTOM(veh) != 0;
    if (m.hasCustomSecondaryRGB) {
        VEHICLE::GET_VEHICLE_CUSTOM_SECONDARY_COLOUR(veh, &m.customR2, &m.customG2, &m.customB2);
    }

    m.windowTint = VEHICLE::GET_VEHICLE_WINDOW_TINT(veh);
    m.wheelType = VEHICLE::GET_VEHICLE_WHEEL_TYPE(veh);
    m.spoiler = VEHICLE::GET_VEHICLE_MOD(veh, 0);
    m.frontBumper = VEHICLE::GET_VEHICLE_MOD(veh, 1);
    m.rearBumper = VEHICLE::GET_VEHICLE_MOD(veh, 2);
    m.sideSkirt = VEHICLE::GET_VEHICLE_MOD(veh, 3);
    m.exhaust = VEHICLE::GET_VEHICLE_MOD(veh, 4);
    m.hood = VEHICLE::GET_VEHICLE_MOD(veh, 7);
    m.engine = VEHICLE::GET_VEHICLE_MOD(veh, 11);
    m.brakes = VEHICLE::GET_VEHICLE_MOD(veh, 12);
    m.transmission = VEHICLE::GET_VEHICLE_MOD(veh, 13);
    m.suspension = VEHICLE::GET_VEHICLE_MOD(veh, 15);
    m.armor = VEHICLE::GET_VEHICLE_MOD(veh, 16);
    m.turbo = VEHICLE::IS_TOGGLE_MOD_ON(veh, 18) != 0;
    m.xenon = VEHICLE::IS_TOGGLE_MOD_ON(veh, 22) != 0;
}

void ApplyVehicleMods(Vehicle veh, const CarMods& m) {
    if (!ENTITY::DOES_ENTITY_EXIST(veh)) return;
    VEHICLE::SET_VEHICLE_MOD_KIT(veh, 0);

    VEHICLE::CLEAR_VEHICLE_CUSTOM_PRIMARY_COLOUR(veh);
    VEHICLE::CLEAR_VEHICLE_CUSTOM_SECONDARY_COLOUR(veh);
    VEHICLE::SET_VEHICLE_COLOURS(veh, m.primaryColor, m.secondaryColor);
    VEHICLE::SET_VEHICLE_EXTRA_COLOURS(veh, m.pearlColor, m.wheelColor);

    if (m.hasCustomPrimaryRGB) {
        VEHICLE::SET_VEHICLE_CUSTOM_PRIMARY_COLOUR(veh, m.customR1, m.customG1, m.customB1);
    }
    if (m.hasCustomSecondaryRGB) {
        VEHICLE::SET_VEHICLE_CUSTOM_SECONDARY_COLOUR(veh, m.customR2, m.customG2, m.customB2);
    }

    if (m.windowTint >= 0) VEHICLE::SET_VEHICLE_WINDOW_TINT(veh, m.windowTint);
    VEHICLE::SET_VEHICLE_WHEEL_TYPE(veh, m.wheelType);
    if (m.spoiler >= 0) VEHICLE::SET_VEHICLE_MOD(veh, 0, m.spoiler, false);
    if (m.frontBumper >= 0) VEHICLE::SET_VEHICLE_MOD(veh, 1, m.frontBumper, false);
    if (m.rearBumper >= 0) VEHICLE::SET_VEHICLE_MOD(veh, 2, m.rearBumper, false);
    if (m.sideSkirt >= 0) VEHICLE::SET_VEHICLE_MOD(veh, 3, m.sideSkirt, false);
    if (m.exhaust >= 0) VEHICLE::SET_VEHICLE_MOD(veh, 4, m.exhaust, false);
    if (m.hood >= 0) VEHICLE::SET_VEHICLE_MOD(veh, 7, m.hood, false);
    if (m.engine >= 0) VEHICLE::SET_VEHICLE_MOD(veh, 11, m.engine, false);
    if (m.brakes >= 0) VEHICLE::SET_VEHICLE_MOD(veh, 12, m.brakes, false);
    if (m.transmission >= 0) VEHICLE::SET_VEHICLE_MOD(veh, 13, m.transmission, false);
    if (m.suspension >= 0) VEHICLE::SET_VEHICLE_MOD(veh, 15, m.suspension, false);
    if (m.armor >= 0) VEHICLE::SET_VEHICLE_MOD(veh, 16, m.armor, false);
    VEHICLE::TOGGLE_VEHICLE_MOD(veh, 18, m.turbo);
    VEHICLE::TOGGLE_VEHICLE_MOD(veh, 22, m.xenon);
}

std::string BuildTuningSummary(const CarMods& m) {
    std::vector<std::string> upgrades;
    if (m.engine >= 0) upgrades.push_back("Engine Lvl " + std::to_string(m.engine + 1));
    if (m.brakes >= 0) upgrades.push_back("Brakes Lvl " + std::to_string(m.brakes + 1));
    if (m.transmission >= 0) upgrades.push_back("Trans Lvl " + std::to_string(m.transmission + 1));
    if (m.turbo) upgrades.push_back("Turbo");
    if (m.armor >= 0) upgrades.push_back("Armor Lvl " + std::to_string(m.armor + 1));
    if (m.spoiler >= 0) upgrades.push_back("Spoiler");
    if (m.frontBumper >= 0 || m.rearBumper >= 0) upgrades.push_back("Bodykit");
    if (m.xenon) upgrades.push_back("Xenon");
    if (m.primaryColor != 4 || m.hasCustomPrimaryRGB) upgrades.push_back("Custom Paint");

    if (upgrades.empty()) return "Stock (Factory Silver)";
    std::string res = "";
    for (size_t i = 0; i < upgrades.size(); i++) {
        res += upgrades[i];
        if (i + 1 < upgrades.size()) res += ", ";
    }
    return res;
}
// ==================== SAVE & LOAD SYSTEM ====================
std::string GetSaveFilePath() {
    char path[MAX_PATH];
    if (GetModuleFileNameA(NULL, path, MAX_PATH) > 0) {
        std::string fullPath(path);
        size_t pos = fullPath.find_last_of("\\/");
        if (pos != std::string::npos) {
            return fullPath.substr(0, pos + 1) + "OneState_GarageSave.dat";
        }
    }
    return "OneState_GarageSave.dat";
}

void SaveOwnedCars() {
    std::ofstream file(GetSaveFilePath(), std::ios::trunc);
    if (!file.is_open()) {
        file.open("OneState_GarageSave.dat", std::ios::trunc);
    }
    if (file.is_open()) {
        for (const auto& car : myOwnedCars) {
            const CarMods& m = car.mods;
            file << car.modelName << "|" << car.displayName << "|" << car.purchasePrice << "|"
                 << car.listedPrice << "|" << (car.isListedForSale ? 1 : 0) << "|"
                 << m.primaryColor << "|" << m.secondaryColor << "|" << m.pearlColor << "|"
                 << m.wheelColor << "|" << (m.hasCustomPrimaryRGB ? 1 : 0) << "|"
                 << m.customR1 << "|" << m.customG1 << "|" << m.customB1 << "|"
                 << (m.hasCustomSecondaryRGB ? 1 : 0) << "|"
                 << m.customR2 << "|" << m.customG2 << "|" << m.customB2 << "|"
                 << m.windowTint << "|" << m.wheelType << "|"
                 << m.spoiler << "|" << m.frontBumper << "|" << m.rearBumper << "|"
                 << m.sideSkirt << "|" << m.exhaust << "|" << m.hood << "|"
                 << m.engine << "|" << m.brakes << "|" << m.transmission << "|"
                 << m.suspension << "|" << m.armor << "|" << (m.turbo ? 1 : 0) << "|"
                 << (m.xenon ? 1 : 0) << "\n";
        }
        file.flush();
        file.close();
    }
}

void LoadOwnedCars() {
    myOwnedCars.clear();
    std::ifstream file(GetSaveFilePath());
    if (!file.is_open()) {
        file.open("OneState_GarageSave.dat");
    }
    std::string line;
    if (file.is_open()) {
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::vector<std::string> tokens;
            std::string item;
            while (std::getline(ss, item, '|')) {
                tokens.push_back(item);
            }
            if (tokens.size() >= 5 && !tokens[0].empty()) {
                try {
                    OwnedCar oc;
                    oc.modelName = tokens[0];
                    oc.displayName = tokens[1];
                    oc.purchasePrice = std::stoi(tokens[2]);
                    oc.listedPrice = std::stoi(tokens[3]);
                    oc.isListedForSale = std::stoi(tokens[4]) != 0;
                    if (tokens.size() >= 32) {
                        oc.mods.primaryColor = std::stoi(tokens[5]);
                        oc.mods.secondaryColor = std::stoi(tokens[6]);
                        oc.mods.pearlColor = std::stoi(tokens[7]);
                        oc.mods.wheelColor = std::stoi(tokens[8]);
                        oc.mods.hasCustomPrimaryRGB = std::stoi(tokens[9]) != 0;
                        oc.mods.customR1 = std::stoi(tokens[10]);
                        oc.mods.customG1 = std::stoi(tokens[11]);
                        oc.mods.customB1 = std::stoi(tokens[12]);
                        oc.mods.hasCustomSecondaryRGB = std::stoi(tokens[13]) != 0;
                        oc.mods.customR2 = std::stoi(tokens[14]);
                        oc.mods.customG2 = std::stoi(tokens[15]);
                        oc.mods.customB2 = std::stoi(tokens[16]);
                        oc.mods.windowTint = std::stoi(tokens[17]);
                        oc.mods.wheelType = std::stoi(tokens[18]);
                        oc.mods.spoiler = std::stoi(tokens[19]);
                        oc.mods.frontBumper = std::stoi(tokens[20]);
                        oc.mods.rearBumper = std::stoi(tokens[21]);
                        oc.mods.sideSkirt = std::stoi(tokens[22]);
                        oc.mods.exhaust = std::stoi(tokens[23]);
                        oc.mods.hood = std::stoi(tokens[24]);
                        oc.mods.engine = std::stoi(tokens[25]);
                        oc.mods.brakes = std::stoi(tokens[26]);
                        oc.mods.transmission = std::stoi(tokens[27]);
                        oc.mods.suspension = std::stoi(tokens[28]);
                        oc.mods.armor = std::stoi(tokens[29]);
                        oc.mods.turbo = std::stoi(tokens[30]) != 0;
                        oc.mods.xenon = std::stoi(tokens[31]) != 0;
                    }
                    myOwnedCars.push_back(oc);
                } catch (...) {}
            }
        }
        file.close();
    }
}
// ==================== CASH SYSTEM & UI HELPERS ====================
int GetPlayerCash() {
    const char* stats[4] = { "MP0_WALLET_BALANCE", "SP0_TOTAL_CASH", "SP1_TOTAL_CASH", "SP2_TOTAL_CASH" };
    int bestVal = 0;
    for (int i = 0; i < 4; i++) {
        int val = 0;
        if (STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY((char*)stats[i]), &val, -1)) {
            if (val > bestVal) bestVal = val;
        }
    }
    return bestVal;
}

void ModifyPlayerCash(int amount) {
    const char* stats[4] = { "MP0_WALLET_BALANCE", "SP0_TOTAL_CASH", "SP1_TOTAL_CASH", "SP2_TOTAL_CASH" };
    for (int i = 0; i < 4; i++) {
        int val = 0;
        Hash h = GAMEPLAY::GET_HASH_KEY((char*)stats[i]);
        if (STATS::STAT_GET_INT(h, &val, -1)) {
            int newVal = val + amount;
            if (newVal < 0) newVal = 0;
            STATS::STAT_SET_INT(h, newVal, true);
        }
    }
}

void ShowNotification(const char* text) {
    nativeInit(0x202709F4C58A0424);
    nativePush("STRING");
    nativeCall();
    SafeAddTextComponent(text);
    nativeInit(0x2ED7843F8F801023);
    nativePush(0);
    nativePush(0);
    nativeCall();
}

void DrawHelpText(const char* text) {
    nativeInit(0x8509B634FBE7DA11);
    nativePush("STRING");
    nativeCall();
    SafeAddTextComponent(text);
    nativeInit(0x238FFE5C7B0498A6);
    nativePush(0);
    nativePush(0);
    nativePush(1);
    nativePush(-1);
    nativeCall();
}

void DrawTextCustom(const char* text, float x, float y, float scale, int r, int g, int b, int a, bool center = false) {
    UI::SET_TEXT_FONT(4);
    UI::SET_TEXT_SCALE(scale, scale);
    UI::SET_TEXT_COLOUR(r, g, b, a);
    UI::SET_TEXT_CENTRE(center);
    UI::SET_TEXT_DROPSHADOW(1, 0, 0, 0, 255);
    nativeInit(0x25FBB336DF1804CB);
    nativePush("STRING");
    nativeCall();
    SafeAddTextComponent(text);
    nativeInit(0xCD015E5BB0D96A57);
    nativePush(x);
    nativePush(y);
    nativeCall();
}

// ==================== VEHICLE SPAWN & 3D PREVIEW ====================
void DeletePreviewVehicle() {
    if (ENTITY::DOES_ENTITY_EXIST(previewVeh)) {
        ENTITY::SET_ENTITY_AS_MISSION_ENTITY(previewVeh, true, true);
        ENTITY::DELETE_ENTITY(&previewVeh);
    }
    previewVeh = 0;
    lastPreviewModel = "";
    pendingPreviewModelHash = 0;
}

Vehicle SpawnCarClean(const char* modelName, Vector3 pos, float heading, const CarMods& mods, bool clearRadius = true, bool isNetworked = true) {
    Hash model = GAMEPLAY::GET_HASH_KEY((char*)modelName);
    if (STREAMING::IS_MODEL_IN_CDIMAGE(model) && STREAMING::IS_MODEL_A_VEHICLE(model)) {
        STREAMING::REQUEST_MODEL(model);
        int timeout = 0;
        while (!STREAMING::HAS_MODEL_LOADED(model) && timeout < 200) {
            WAIT(10);
            timeout++;
        }
        if (STREAMING::HAS_MODEL_LOADED(model)) {
            if (clearRadius) {
                GAMEPLAY::CLEAR_AREA_OF_VEHICLES(pos.x, pos.y, pos.z, 3.8f, false, false, false, false, false, false);
            }
            Vehicle veh = VEHICLE::CREATE_VEHICLE(model, pos.x, pos.y, pos.z + 0.35f, heading, isNetworked, true, false);
            if (ENTITY::DOES_ENTITY_EXIST(veh)) {
                ENTITY::SET_ENTITY_AS_MISSION_ENTITY(veh, true, true);
                if (isNetworked) {
                    SyncEntityOverNetwork(veh);
                }
                SafeSetVehicleOnGround(veh);
                ApplyVehicleMods(veh, mods);
                VEHICLE::SET_VEHICLE_DOORS_LOCKED(veh, 1);
                VEHICLE::SET_VEHICLE_ENGINE_ON(veh, true, true, false);
                STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(model);
                return veh;
            }
        }
    }
    return 0;
}
void UpdateDealershipPreview(const std::string& modelName) {
    if (modelName == lastPreviewModel && ENTITY::DOES_ENTITY_EXIST(previewVeh)) {
        float h = ENTITY::GET_ENTITY_HEADING(previewVeh);
        ENTITY::SET_ENTITY_HEADING(previewVeh, h + 0.8f);
        return;
    }

    if (modelName != lastPreviewModel) {
        DeletePreviewVehicle();
        lastPreviewModel = modelName;
        pendingPreviewModelHash = GAMEPLAY::GET_HASH_KEY((char*)modelName.c_str());
        if (STREAMING::IS_MODEL_IN_CDIMAGE(pendingPreviewModelHash) && STREAMING::IS_MODEL_A_VEHICLE(pendingPreviewModelHash)) {
            STREAMING::REQUEST_MODEL(pendingPreviewModelHash);
        } else {
            pendingPreviewModelHash = 0;
        }
    }

    if (pendingPreviewModelHash != 0 && !ENTITY::DOES_ENTITY_EXIST(previewVeh)) {
        if (STREAMING::HAS_MODEL_LOADED(pendingPreviewModelHash)) {
            previewVeh = VEHICLE::CREATE_VEHICLE(pendingPreviewModelHash, dealershipPreviewPos.x, dealershipPreviewPos.y, dealershipPreviewPos.z + 0.2f, 150.0f, false, true, false);
            if (ENTITY::DOES_ENTITY_EXIST(previewVeh)) {
                ENTITY::SET_ENTITY_AS_MISSION_ENTITY(previewVeh, true, true);
                SafeSetVehicleOnGround(previewVeh);
                CarMods silverDefault;
                ApplyVehicleMods(previewVeh, silverDefault);
                VEHICLE::SET_VEHICLE_DOORS_LOCKED(previewVeh, 2);
                ENTITY::FREEZE_ENTITY_POSITION(previewVeh, true);
                ENTITY::SET_ENTITY_INVINCIBLE(previewVeh, true);
                ENTITY::SET_ENTITY_COLLISION(previewVeh, false, false);
                VEHICLE::SET_VEHICLE_LIGHTS(previewVeh, 2);
            }
            STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(pendingPreviewModelHash);
            pendingPreviewModelHash = 0;
        }
    }
}

void BuildCategoryFilter(int cat) {
    filteredCategoryIndices.clear();
    for (int i = 0; i < (int)dealershipCars.size(); i++) {
        if (dealershipCars[i].category == cat) {
            filteredCategoryIndices.push_back(i);
        }
    }
}

// ==================== ONLINE MARKET MULTI-PLAYER LOGIC ====================
MarketDisplaySlot FindFreeOnlineDisplaySlot() {
    const int arrSize = 1024;
    Vehicle vehicles[arrSize];
    int count = worldGetAllVehicles(vehicles, arrSize);

    for (size_t s = 0; s < onlineDisplaySlots.size(); s++) {
        bool occupied = false;
        for (int i = 0; i < count; i++) {
            if (ENTITY::DOES_ENTITY_EXIST(vehicles[i]) && vehicles[i] != previewVeh) {
                Vector3 vPos = ENTITY::GET_ENTITY_COORDS(vehicles[i], true);
                float d = SYSTEM::VDIST(vPos.x, vPos.y, vPos.z, onlineDisplaySlots[s].pos.x, onlineDisplaySlots[s].pos.y, onlineDisplaySlots[s].pos.z);
                if (d < 2.8f) {
                    occupied = true;
                    break;
                }
            }
        }
        if (!occupied) {
            return onlineDisplaySlots[s];
        }
    }
    return onlineDisplaySlots[0];
}

void PlaceCarOnOnlineMarket(int ownedIdx, int sellPrice, bool isAutoRelist) {
    if (ownedIdx < 0 || ownedIdx >= (int)myOwnedCars.size()) return;
    OwnedCar& carToSell = myOwnedCars[ownedIdx];
    if (sellPrice <= 0) sellPrice = carToSell.purchasePrice;
    carToSell.listedPrice = sellPrice;

    if (ENTITY::DOES_ENTITY_EXIST(currentActivePersonalVeh)) {
        if (currentActiveCarIdx == ownedIdx) {
            CaptureVehicleMods(currentActivePersonalVeh, carToSell.mods);
            SaveOwnedCars();
        }
        ENTITY::SET_ENTITY_AS_MISSION_ENTITY(currentActivePersonalVeh, true, true);
        ENTITY::DELETE_ENTITY(&currentActivePersonalVeh);
        currentActivePersonalVeh = 0;
        currentActiveCarIdx = -1;
    }

    MarketDisplaySlot freeSlot = FindFreeOnlineDisplaySlot();
    Vehicle v = SpawnCarClean(carToSell.modelName.c_str(), freeSlot.pos, freeSlot.heading, carToSell.mods, false, true);
    if (ENTITY::DOES_ENTITY_EXIST(v)) {
        int priceUnits = sellPrice / 10000;
        if (priceUnits <= 0) priceUnits = 1;
        std::string plateCode = "SALE" + std::to_string(priceUnits);
        VEHICLE::SET_VEHICLE_NUMBER_PLATE_TEXT(v, (char*)plateCode.c_str());
        VEHICLE::SET_VEHICLE_DOORS_LOCKED(v, 2);
        ENTITY::FREEZE_ENTITY_POSITION(v, true);
        ENTITY::SET_ENTITY_INVINCIBLE(v, true);
        SyncEntityOverNetwork(v);

        for (size_t k = 0; k < myOwnedCars.size(); k++) {
            myOwnedCars[k].isListedForSale = false;
        }
        carToSell.isListedForSale = true;
        myListedOnlineVeh = v;
        myListedCarIndex = ownedIdx;
        SaveOwnedCars();

        if (isAutoRelist) {
            ShowNotification("~g~Your listed vehicle is automatically back on the Online Market!");
        } else {
            ShowNotification("~g~Vehicle listed on Online Market for all players!");
        }
    }
}

void CheckAutoRelistOnSessionJoin() {
    if (hasAutoRelistedOnJoin) return;
    if ((GetTickCount() - scriptStartTime) < 4000) return;

    hasAutoRelistedOnJoin = true;
    for (int i = 0; i < (int)myOwnedCars.size(); i++) {
        if (myOwnedCars[i].isListedForSale) {
            int p = myOwnedCars[i].listedPrice > 0 ? myOwnedCars[i].listedPrice : myOwnedCars[i].purchasePrice;
            PlaceCarOnOnlineMarket(i, p, true);
            break;
        }
    }
}

void CheckIfMyCarWasSold() {
    if (myListedCarIndex >= 0 && myListedCarIndex < (int)myOwnedCars.size() && myListedOnlineVeh != 0) {
        if (ENTITY::DOES_ENTITY_EXIST(myListedOnlineVeh)) {
            const char* plate = SafeGetPlateText(myListedOnlineVeh);
            std::string pStr(plate ? plate : "");
            if (pStr == "SOLD") {
                int earned = myOwnedCars[myListedCarIndex].listedPrice > 0 ? myOwnedCars[myListedCarIndex].listedPrice : myOwnedCars[myListedCarIndex].purchasePrice;
                ModifyPlayerCash(earned);

                RequestControlOfEntity(myListedOnlineVeh);
                ENTITY::SET_ENTITY_AS_MISSION_ENTITY(myListedOnlineVeh, true, true);
                ENTITY::DELETE_ENTITY(&myListedOnlineVeh);

                myOwnedCars.erase(myOwnedCars.begin() + myListedCarIndex);
                SaveOwnedCars();
                myListedOnlineVeh = 0;
                myListedCarIndex = -1;
                ShowNotification("~g~Your vehicle was sold to another player! Cash added to your account.");
            }
        }
    }
}
void ScanOnlineMarketCars() {
    scannedOnlineCars.clear();
    const int arrSize = 1024;
    Vehicle vehicles[arrSize];
    int count = worldGetAllVehicles(vehicles, arrSize);

    for (int i = 0; i < count; i++) {
        Vehicle veh = vehicles[i];
        if (ENTITY::DOES_ENTITY_EXIST(veh) && veh != previewVeh) {
            Vector3 vPos = ENTITY::GET_ENTITY_COORDS(veh, true);
            float dist = SYSTEM::VDIST(vPos.x, vPos.y, vPos.z, onlineMarketPos.x, onlineMarketPos.y, onlineMarketPos.z);
            if (dist < 65.0f) {
                const char* plate = SafeGetPlateText(veh);
                std::string plateStr(plate ? plate : "");
                if (plateStr.find("SALE") != std::string::npos) {
                    Hash model = ENTITY::GET_ENTITY_MODEL(veh);
                    std::string foundModel = "adder";
                    std::string foundName = "Custom Vehicle";
                    for (const auto& dc : dealershipCars) {
                        if (GAMEPLAY::GET_HASH_KEY((char*)dc.modelName.c_str()) == model) {
                            foundModel = dc.modelName;
                            foundName = dc.name;
                            break;
                        }
                    }

                    int price = 500000;
                    try {
                        std::string numPart = plateStr.substr(4);
                        int val = std::stoi(numPart);
                        if (val > 0) price = val * 10000;
                    } catch (...) {}

                    int speedMPH = (int)(SafeGetModelMaxSpeed(model) * 2.23694f);
                    if (speedMPH <= 0) speedMPH = 135;
                    int accelPct = (int)(SafeGetModelAcceleration(model) * 100.0f);
                    if (accelPct <= 0) accelPct = 65;
                    int brakePct = (int)(SafeGetModelMaxBraking(model) * 50.0f);
                    if (brakePct <= 0) brakePct = 60;

                    CarMods listedMods;
                    CaptureVehicleMods(veh, listedMods);
                    std::string summary = BuildTuningSummary(listedMods);
                    if (veh == myListedOnlineVeh) {
                        summary += " [YOUR LISTING]";
                    }

                    scannedOnlineCars.push_back({ veh, foundModel, foundName, price, speedMPH, accelPct, brakePct, summary, listedMods });
                }
            }
        }
    }
}

// ==================== MAP BLIPS & CONTROLS ====================
void SetupBlips() {
    Blip dealerBlip = UI::ADD_BLIP_FOR_COORD(dealershipPos.x, dealershipPos.y, dealershipPos.z);
    UI::SET_BLIP_SPRITE(dealerBlip, 225);
    UI::SET_BLIP_COLOUR(dealerBlip, 2);
    UI::SET_BLIP_AS_SHORT_RANGE(dealerBlip, true);
    UI::BEGIN_TEXT_COMMAND_SET_BLIP_NAME("STRING");
    SafeAddTextComponent("SHADAXU Dealership & Market");
    UI::END_TEXT_COMMAND_SET_BLIP_NAME(dealerBlip);

    for (size_t i = 0; i < parkingSpots.size(); i++) {
        Blip pBlip = UI::ADD_BLIP_FOR_COORD(parkingSpots[i].markerPos.x, parkingSpots[i].markerPos.y, parkingSpots[i].markerPos.z);
        UI::SET_BLIP_SPRITE(pBlip, 357);
        UI::SET_BLIP_COLOUR(pBlip, 3);
        UI::SET_BLIP_AS_SHORT_RANGE(pBlip, true);
        UI::BEGIN_TEXT_COMMAND_SET_BLIP_NAME("STRING");
        SafeAddTextComponent(i == 0 ? "Shopping Parking (Owned Cars)" : "Personal Garage");
        UI::END_TEXT_COMMAND_SET_BLIP_NAME(pBlip);
    }
}

bool CanPressButton() {
    return (GetTickCount() - lastInputTime) > 300;
}

void RegisterButtonPress() {
    lastInputTime = GetTickCount();
}

bool IsASprintPressed() {
    if (!CanPressButton()) return false;
    if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 21) || CONTROLS::IS_CONTROL_JUST_PRESSED(0, 21)) {
        RegisterButtonPress();
        return true;
    }
    return false;
}

bool IsXJumpPressed() {
    if (!CanPressButton()) return false;
    if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 22) || CONTROLS::IS_CONTROL_JUST_PRESSED(0, 22)) {
        RegisterButtonPress();
        return true;
    }
    return false;
}

bool IsDownArrowPressed() {
    if (!CanPressButton()) return false;
    if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 173) || CONTROLS::IS_CONTROL_JUST_PRESSED(0, 173)) {
        RegisterButtonPress();
        return true;
    }
    return false;
}

bool IsUpArrowPressed() {
    if (!CanPressButton()) return false;
    if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 172) || CONTROLS::IS_CONTROL_JUST_PRESSED(0, 172)) {
        RegisterButtonPress();
        return true;
    }
    return false;
}
// ==================== MENU INTERFACE ====================
void DrawFiveMStyleUI() {
    if (currentMenu == MENU_NONE) return;

    CONTROLS::DISABLE_CONTROL_ACTION(0, 21, true);  // A (Sprint)
    CONTROLS::DISABLE_CONTROL_ACTION(0, 22, true);  // X (Jump)
    CONTROLS::DISABLE_CONTROL_ACTION(0, 173, true); // Down Arrow next to F
    CONTROLS::DISABLE_CONTROL_ACTION(0, 172, true); // Up Arrow
    CONTROLS::DISABLE_CONTROL_ACTION(0, 30, true);  // Left Stick Left/Right
    CONTROLS::DISABLE_CONTROL_ACTION(0, 31, true);  // Left Stick Up/Down
    CONTROLS::DISABLE_CONTROL_ACTION(0, 32, true);  // Move Up
    CONTROLS::DISABLE_CONTROL_ACTION(0, 33, true);  // Move Down
    CONTROLS::DISABLE_CONTROL_ACTION(0, 34, true);  // Move Left
    CONTROLS::DISABLE_CONTROL_ACTION(0, 35, true);  // Move Right

    float menuX = 0.16f;
    float menuY = 0.68f;
    SafeDrawRect(menuX, menuY, 0.28f, 0.54f, 15, 18, 25, 235);
    SafeDrawRect(menuX, 0.42f, 0.28f, 0.06f, 0, 140, 255, 255);

    DrawTextCustom("SHADAXU", menuX, 0.402f, 0.55f, 255, 255, 255, 255, true);

    int cash = GetPlayerCash();
    std::string cashText = "Cash: $" + std::to_string(cash);
    DrawTextCustom(cashText.c_str(), 0.03f, 0.485f, 0.38f, 100, 255, 100, 255);
    DrawTextCustom("[A] Select   |   [Down] Next   |   [X] Back/Close", 0.03f, 0.91f, 0.30f, 220, 220, 220, 255);

    // 1A. DEALERSHIP CATEGORY SELECTION MENU
    if (currentMenu == MENU_DEALERSHIP_CATS) {
        DrawTextCustom("DEALERSHIP CATEGORIES", menuX, 0.455f, 0.38f, 0, 200, 255, 255, true);
        const char* catNames[4] = {
            "1. Super & Racing",
            "2. Sports & Tuners",
            "3. SUVs & Off-Road",
            "4. Muscle, Sedans & Bikes"
        };
        for (int i = 0; i < 4; i++) {
            float yPos = 0.54f + (i * 0.055f);
            if (i == menuIndex) SafeDrawRect(menuX, yPos + 0.015f, 0.26f, 0.045f, 0, 140, 255, 200);
            DrawTextCustom(catNames[i], 0.04f, yPos, 0.38f, 255, 255, 255, 255);
        }

        if (IsDownArrowPressed()) {
            menuIndex = (menuIndex + 1) % 4;
        }
        else if (IsASprintPressed()) {
            selectedCategory = menuIndex;
            BuildCategoryFilter(selectedCategory);
            menuIndex = 0;
            currentMenu = MENU_DEALERSHIP_LIST;
        }
        else if (IsXJumpPressed()) {
            DeletePreviewVehicle();
            currentMenu = MENU_NONE;
        }
    }
    // 1B. DEALERSHIP VEHICLE LIST FOR SELECTED CATEGORY
    else if (currentMenu == MENU_DEALERSHIP_LIST) {
        const char* catHeaders[4] = { "SUPER & RACING", "SPORTS & TUNERS", "SUVS & OFF-ROAD", "MUSCLE, SEDANS & BIKES" };
        DrawTextCustom(catHeaders[selectedCategory], menuX, 0.455f, 0.38f, 0, 200, 255, 255, true);

        int maxItems = (int)filteredCategoryIndices.size();
        if (maxItems > 0) {
            if (menuIndex >= maxItems) menuIndex = 0;
            CarData& selCar = dealershipCars[filteredCategoryIndices[menuIndex]];
            UpdateDealershipPreview(selCar.modelName);

            int startIdx = (menuIndex / 7) * 7;
            for (int i = startIdx; i < startIdx + 7 && i < maxItems; i++) {
                float yPos = 0.53f + ((i - startIdx) * 0.048f);
                if (i == menuIndex) SafeDrawRect(menuX, yPos + 0.015f, 0.26f, 0.042f, 0, 140, 255, 200);
                CarData& itemCar = dealershipCars[filteredCategoryIndices[i]];
                std::string label = itemCar.name + " - $" + std::to_string(itemCar.price);
                DrawTextCustom(label.c_str(), 0.04f, yPos, 0.35f, 255, 255, 255, 255);
            }

            Hash mHash = GAMEPLAY::GET_HASH_KEY((char*)selCar.modelName.c_str());
            int spd = (int)(SafeGetModelMaxSpeed(mHash) * 2.23694f);
            if (spd <= 0) spd = 140;
            int acc = (int)(SafeGetModelAcceleration(mHash) * 100.0f);
            if (acc <= 0) acc = 70;

            SafeDrawRect(0.84f, 0.26f, 0.22f, 0.23f, 15, 18, 25, 230);
            DrawTextCustom(selCar.name.c_str(), 0.84f, 0.155f, 0.44f, 0, 200, 255, 255, true);
            DrawTextCustom(("Price: $" + std::to_string(selCar.price)).c_str(), 0.74f, 0.200f, 0.38f, 100, 255, 100, 255);
            DrawTextCustom(("Top Speed: " + std::to_string(spd) + " MPH").c_str(), 0.74f, 0.240f, 0.36f, 255, 255, 255, 255);
            DrawTextCustom(("Acceleration: " + std::to_string(acc) + "%").c_str(), 0.74f, 0.280f, 0.36f, 255, 255, 255, 255);
            DrawTextCustom("Factory Color: Silver", 0.74f, 0.320f, 0.36f, 200, 210, 225, 255);

            if (IsDownArrowPressed()) {
                menuIndex = (menuIndex + 1) % maxItems;
            }
            else if (IsASprintPressed()) {
                if (cash >= selCar.price) {
                    DeletePreviewVehicle();
                    ModifyPlayerCash(-selCar.price);

                    CarMods silverFactoryMods;
                    myOwnedCars.push_back({ selCar.modelName, selCar.name, selCar.price, selCar.price, false, silverFactoryMods });
                    SaveOwnedCars();

                    if (ENTITY::DOES_ENTITY_EXIST(currentActivePersonalVeh)) {
                        ENTITY::SET_ENTITY_AS_MISSION_ENTITY(currentActivePersonalVeh, true, true);
                        ENTITY::DELETE_ENTITY(&currentActivePersonalVeh);
                        currentActivePersonalVeh = 0;
                    }

                    Vehicle v = SpawnCarClean(selCar.modelName.c_str(), dealershipRoadSpawn, 340.0f, silverFactoryMods, true, true);
                    if (ENTITY::DOES_ENTITY_EXIST(v)) {
                        PED::SET_PED_INTO_VEHICLE(PLAYER::PLAYER_PED_ID(), v, -1);
                        currentActivePersonalVeh = v;
                        currentActiveCarIdx = (int)myOwnedCars.size() - 1;
                    }
                    ShowNotification("~g~Purchased in Silver and saved to your garage!");
                    currentMenu = MENU_NONE;
                } else {
                    ShowNotification("~r~Insufficient cash!");
                }
            }
            else if (IsXJumpPressed()) {
                DeletePreviewVehicle();
                menuIndex = selectedCategory;
                currentMenu = MENU_DEALERSHIP_CATS;
            }
        }
    }
// 2. PERSONAL GARAGE & SHOPPING PARKING MENU
    else if (currentMenu == MENU_PARKING) {
        DrawTextCustom(activeParkingIdx == 0 ? "SHOPPING PARKING" : "PERSONAL GARAGE", menuX, 0.455f, 0.40f, 0, 200, 255, 255, true);
        if (myOwnedCars.empty()) {
            DrawTextCustom("You do not own any vehicles!", menuX, 0.62f, 0.40f, 255, 100, 100, 255, true);
            if (IsXJumpPressed()) {
                currentMenu = MENU_NONE;
            }
        } else {
            int maxItems = (int)myOwnedCars.size();
            if (menuIndex >= maxItems) menuIndex = 0;
            int startIdx = (menuIndex / 7) * 7;

            for (int i = startIdx; i < startIdx + 7 && i < maxItems; i++) {
                float yPos = 0.53f + ((i - startIdx) * 0.048f);
                if (i == menuIndex) SafeDrawRect(menuX, yPos + 0.015f, 0.26f, 0.042f, 0, 140, 255, 200);
                std::string title = myOwnedCars[i].displayName;
                if (myOwnedCars[i].isListedForSale) title += " [FOR SALE]";
                DrawTextCustom(title.c_str(), 0.04f, yPos, 0.36f, 255, myOwnedCars[i].isListedForSale ? 180 : 255, myOwnedCars[i].isListedForSale ? 50 : 255, 255);
            }

            OwnedCar& previewOwned = myOwnedCars[menuIndex];
            std::string ownedTuning = BuildTuningSummary(previewOwned.mods);
            SafeDrawRect(0.84f, 0.25f, 0.24f, 0.18f, 15, 18, 25, 230);
            DrawTextCustom(previewOwned.displayName.c_str(), 0.84f, 0.170f, 0.42f, 0, 200, 255, 255, true);
            DrawTextCustom("Saved Paint & Tuning:", 0.73f, 0.220f, 0.35f, 100, 255, 100, 255);
            DrawTextCustom(ownedTuning.c_str(), 0.73f, 0.260f, 0.32f, 255, 255, 255, 255);

            if (IsDownArrowPressed()) {
                menuIndex = (menuIndex + 1) % maxItems;
            }
            else if (IsASprintPressed()) {
                OwnedCar& chosen = myOwnedCars[menuIndex];
                if (chosen.isListedForSale) {
                    ShowNotification("~r~This vehicle is listed for sale! Cancel sale first.");
                } else {
                    bool canSpawn = true;
                    if (ENTITY::DOES_ENTITY_EXIST(currentActivePersonalVeh)) {
                        bool isDestroyed = SafeIsEntityDead(currentActivePersonalVeh) ||
                                           !VEHICLE::IS_VEHICLE_DRIVEABLE(currentActivePersonalVeh, false) ||
                                           ENTITY::GET_ENTITY_HEALTH(currentActivePersonalVeh) <= 0 ||
                                           VEHICLE::GET_VEHICLE_ENGINE_HEALTH(currentActivePersonalVeh) <= 0.0f;

                        Vector3 vPos = ENTITY::GET_ENTITY_COORDS(currentActivePersonalVeh, true);
                        Vector3 pPos = ENTITY::GET_ENTITY_COORDS(PLAYER::PLAYER_PED_ID(), true);
                        float dist = SYSTEM::VDIST(vPos.x, vPos.y, vPos.z, pPos.x, pPos.y, pPos.z);
                        bool isFarAway = (dist > 150.0f);

                        if (!isDestroyed && !isFarAway) {
                            canSpawn = false;
                            ShowNotification("~y~Your vehicle is already active nearby! Only respawn if destroyed or far away.");
                        } else {
                            ENTITY::SET_ENTITY_AS_MISSION_ENTITY(currentActivePersonalVeh, true, true);
                            ENTITY::DELETE_ENTITY(&currentActivePersonalVeh);
                            currentActivePersonalVeh = 0;
                        }
                    }

                    if (canSpawn) {
                        ParkingLocation& pLoc = parkingSpots[activeParkingIdx];
                        Vehicle v = SpawnCarClean(chosen.modelName.c_str(), pLoc.spawnPos, pLoc.heading, chosen.mods, true, true);
                        if (ENTITY::DOES_ENTITY_EXIST(v)) {
                            PED::SET_PED_INTO_VEHICLE(PLAYER::PLAYER_PED_ID(), v, -1);
                            currentActivePersonalVeh = v;
                            currentActiveCarIdx = menuIndex;
                            ShowNotification("~g~Spawned with your exact saved color & tuning!");
                        }
                        currentMenu = MENU_NONE;
                    }
                }
            }
            else if (IsXJumpPressed()) {
                currentMenu = MENU_NONE;
            }
        }
    }
    // 3. ONLINE MARKET MAIN MENU
    else if (currentMenu == MENU_ONLINE_MAIN) {
        DrawTextCustom("ONLINE CAR MARKET", menuX, 0.455f, 0.40f, 0, 200, 255, 255, true);
        const char* options[3] = {
            "1. Buy Online Vehicles",
            "2. Sell My Vehicles",
            "3. Cancel Active Sale"
        };
        for (int i = 0; i < 3; i++) {
            float yPos = 0.55f + (i * 0.055f);
            if (i == menuIndex) SafeDrawRect(menuX, yPos + 0.015f, 0.26f, 0.045f, 0, 140, 255, 200);
            DrawTextCustom(options[i], 0.04f, yPos, 0.38f, 255, 255, 255, 255);
        }

        if (IsDownArrowPressed()) {
            menuIndex = (menuIndex + 1) % 3;
        }
        else if (IsASprintPressed()) {
            if (menuIndex == 0) {
                ScanOnlineMarketCars();
                menuIndex = 0;
                currentMenu = MENU_ONLINE_BUY;
            } else if (menuIndex == 1) {
                menuIndex = 0;
                customSellPrice = 0;
                currentMenu = MENU_ONLINE_SELL;
            } else {
                if (myListedCarIndex >= 0 && myListedCarIndex < (int)myOwnedCars.size()) {
                    myOwnedCars[myListedCarIndex].isListedForSale = false;
                    if (ENTITY::DOES_ENTITY_EXIST(myListedOnlineVeh)) {
                        RequestControlOfEntity(myListedOnlineVeh);
                        ENTITY::SET_ENTITY_AS_MISSION_ENTITY(myListedOnlineVeh, true, true);
                        ENTITY::DELETE_ENTITY(&myListedOnlineVeh);
                    }
                    myListedOnlineVeh = 0;
                    myListedCarIndex = -1;
                    SaveOwnedCars();
                    ShowNotification("~y~Sale canceled! Vehicle returned to your garage.");
                    currentMenu = MENU_NONE;
                } else {
                    ShowNotification("~r~You have no active vehicle listed for sale!");
                }
            }
        }
        else if (IsXJumpPressed()) {
            currentMenu = MENU_NONE;
        }
    }
// 4. BUY ONLINE VEHICLES LIST (WORKS FOR ALL PLAYERS IN SESSION)
    else if (currentMenu == MENU_ONLINE_BUY) {
        DrawTextCustom("BUY ONLINE VEHICLES", menuX, 0.455f, 0.40f, 0, 200, 255, 255, true);
        if (scannedOnlineCars.empty()) {
            DrawTextCustom("No vehicles listed for sale right now!", menuX, 0.62f, 0.36f, 255, 150, 100, 255, true);
            if (IsXJumpPressed()) {
                menuIndex = 0;
                currentMenu = MENU_ONLINE_MAIN;
            }
        } else {
            int maxItems = (int)scannedOnlineCars.size();
            if (menuIndex >= maxItems) menuIndex = 0;
            int startIdx = (menuIndex / 7) * 7;

            for (int i = startIdx; i < startIdx + 7 && i < maxItems; i++) {
                float yPos = 0.53f + ((i - startIdx) * 0.048f);
                if (i == menuIndex) SafeDrawRect(menuX, yPos + 0.015f, 0.26f, 0.042f, 0, 140, 255, 200);
                std::string label = scannedOnlineCars[i].displayName + " - $" + std::to_string(scannedOnlineCars[i].price);
                DrawTextCustom(label.c_str(), 0.04f, yPos, 0.36f, 255, 255, 255, 255);
            }

            OnlineListing& item = scannedOnlineCars[menuIndex];
            SafeDrawRect(0.83f, 0.27f, 0.26f, 0.26f, 15, 18, 25, 235);
            DrawTextCustom(item.displayName.c_str(), 0.83f, 0.150f, 0.44f, 0, 200, 255, 255, true);
            DrawTextCustom(("Price: $" + std::to_string(item.price)).c_str(), 0.71f, 0.195f, 0.38f, 100, 255, 100, 255);
            DrawTextCustom(("Top Speed: " + std::to_string(item.topSpeedMPH) + " MPH").c_str(), 0.71f, 0.235f, 0.35f, 255, 255, 255, 255);
            DrawTextCustom(("Accel: " + std::to_string(item.accelPct) + "%  |  Brake: " + std::to_string(item.brakingPct) + "%").c_str(), 0.71f, 0.275f, 0.34f, 255, 255, 255, 255);
            DrawTextCustom("Installed Tuning & Paint:", 0.71f, 0.315f, 0.35f, 255, 215, 0, 255);
            DrawTextCustom(item.tuningSummary.c_str(), 0.71f, 0.350f, 0.31f, 180, 255, 180, 255);

            if (IsDownArrowPressed()) {
                menuIndex = (menuIndex + 1) % maxItems;
            }
            else if (IsASprintPressed()) {
                if (item.vehHandle == myListedOnlineVeh) {
                    ShowNotification("~y~This is your own listed vehicle! Use Cancel Active Sale to take it back.");
                } else if (cash >= item.price) {
                    ModifyPlayerCash(-item.price);
                    myOwnedCars.push_back({ item.modelName, item.displayName, item.price, item.price, false, item.mods });
                    SaveOwnedCars();

                    RequestControlOfEntity(item.vehHandle);
                    VEHICLE::SET_VEHICLE_NUMBER_PLATE_TEXT(item.vehHandle, "SOLD");

                    if (ENTITY::DOES_ENTITY_EXIST(currentActivePersonalVeh)) {
                        ENTITY::SET_ENTITY_AS_MISSION_ENTITY(currentActivePersonalVeh, true, true);
                        ENTITY::DELETE_ENTITY(&currentActivePersonalVeh);
                        currentActivePersonalVeh = 0;
                    }
                    Vehicle boughtVeh = SpawnCarClean(item.modelName.c_str(), dealershipRoadSpawn, 340.0f, item.mods, true, true);
                    if (ENTITY::DOES_ENTITY_EXIST(boughtVeh)) {
                        PED::SET_PED_INTO_VEHICLE(PLAYER::PLAYER_PED_ID(), boughtVeh, -1);
                        currentActivePersonalVeh = boughtVeh;
                        currentActiveCarIdx = (int)myOwnedCars.size() - 1;
                    }

                    ShowNotification("~g~Online vehicle purchased! Saved to your garage.");
                    currentMenu = MENU_NONE;
                } else {
                    ShowNotification("~r~Insufficient cash!");
                }
            }
            else if (IsXJumpPressed()) {
                menuIndex = 0;
                currentMenu = MENU_ONLINE_MAIN;
            }
        }
    }
    // 5. SELL MY VEHICLES LIST (WITH CUSTOM PRICE ADJUSTMENT LIKE ONE STATE RP)
    else if (currentMenu == MENU_ONLINE_SELL) {
        DrawTextCustom("SELL MY VEHICLES", menuX, 0.455f, 0.40f, 0, 200, 255, 255, true);
        if (myOwnedCars.empty()) {
            DrawTextCustom("You have no vehicles in your garage!", menuX, 0.62f, 0.36f, 255, 100, 100, 255, true);
            if (IsXJumpPressed()) {
                menuIndex = 1;
                currentMenu = MENU_ONLINE_MAIN;
            }
        } else {
            int maxItems = (int)myOwnedCars.size();
            if (menuIndex >= maxItems) menuIndex = 0;
            if (customSellPrice <= 0) customSellPrice = myOwnedCars[menuIndex].purchasePrice;

            int startIdx = (menuIndex / 7) * 7;
            for (int i = startIdx; i < startIdx + 7 && i < maxItems; i++) {
                float yPos = 0.53f + ((i - startIdx) * 0.048f);
                if (i == menuIndex) SafeDrawRect(menuX, yPos + 0.015f, 0.26f, 0.042f, 0, 140, 255, 200);
                int showP = (i == menuIndex) ? customSellPrice : myOwnedCars[i].purchasePrice;
                std::string label = myOwnedCars[i].displayName + " - $" + std::to_string(showP);
                DrawTextCustom(label.c_str(), 0.04f, yPos, 0.36f, 255, 255, 255, 255);
            }

            SafeDrawRect(0.84f, 0.24f, 0.24f, 0.16f, 15, 18, 25, 230);
            DrawTextCustom("ONE STATE MARKET PRICE", 0.84f, 0.170f, 0.38f, 0, 200, 255, 255, true);
            DrawTextCustom(("Set Price: $" + std::to_string(customSellPrice)).c_str(), 0.73f, 0.215f, 0.38f, 100, 255, 100, 255);
            DrawTextCustom("[Up Arrow] +$50,000 Price", 0.73f, 0.260f, 0.33f, 255, 215, 0, 255);

            if (IsDownArrowPressed()) {
                menuIndex = (menuIndex + 1) % maxItems;
                customSellPrice = myOwnedCars[menuIndex].purchasePrice;
            }
            else if (IsUpArrowPressed()) {
                customSellPrice += 50000;
                if (customSellPrice > myOwnedCars[menuIndex].purchasePrice * 3) {
                    customSellPrice = myOwnedCars[menuIndex].purchasePrice / 2;
                }
            }
            else if (IsASprintPressed()) {
                if (myListedCarIndex != -1) {
                    ShowNotification("~r~You already have a vehicle listed for sale!");
                } else {
                    PlaceCarOnOnlineMarket(menuIndex, customSellPrice, false);
                    currentMenu = MENU_NONE;
                }
            }
            else if (IsXJumpPressed()) {
                menuIndex = 1;
                currentMenu = MENU_ONLINE_MAIN;
            }
        }
    }
}

// ==================== MAIN SCRIPT LOOP ====================
void ScriptMain() {
    scriptStartTime = GetTickCount();
    LoadOwnedCars();
    SetupBlips();

    while (true) {
        CheckAutoRelistOnSessionJoin();
        CheckIfMyCarWasSold();

        if (ENTITY::DOES_ENTITY_EXIST(currentActivePersonalVeh) && currentActiveCarIdx >= 0 && currentActiveCarIdx < (int)myOwnedCars.size()) {
            if ((GetTickCount() - lastModSyncTime) > 1500) {
                lastModSyncTime = GetTickCount();
                CaptureVehicleMods(currentActivePersonalVeh, myOwnedCars[currentActiveCarIdx].mods);
                SaveOwnedCars();
            }
        }

        DrawTextCustom("By.Malo", 0.94f, 0.955f, 0.38f, 255, 255, 255, 190, true);

        Ped playerPed = PLAYER::PLAYER_PED_ID();
        Vector3 pPos = ENTITY::GET_ENTITY_COORDS(playerPed, true);

        // 1. Dealership Marker (Green)
        SafeDrawMarker(1, dealershipPos.x, dealershipPos.y, dealershipPos.z - 1.0f, 3.0f, 3.0f, 1.0f, 0, 255, 0, 150);
        if (SYSTEM::VDIST(pPos.x, pPos.y, pPos.z, dealershipPos.x, dealershipPos.y, dealershipPos.z) < 2.5f && currentMenu == MENU_NONE) {
            DrawHelpText("Press ~INPUT_SPRINT~ (A) to open Car Dealership");
            if (IsASprintPressed()) {
                menuIndex = 0;
                currentMenu = MENU_DEALERSHIP_CATS;
            }
        }

        // 2. Online Car Market Marker (Yellow)
        SafeDrawMarker(1, onlineMarketPos.x, onlineMarketPos.y, onlineMarketPos.z - 1.0f, 3.0f, 3.0f, 1.0f, 255, 200, 0, 150);
        if (SYSTEM::VDIST(pPos.x, pPos.y, pPos.z, onlineMarketPos.x, onlineMarketPos.y, onlineMarketPos.z) < 2.5f && currentMenu == MENU_NONE) {
            DrawHelpText("Press ~INPUT_SPRINT~ (A) to open Online Car Market");
            if (IsASprintPressed()) {
                menuIndex = 0;
                currentMenu = MENU_ONLINE_MAIN;
            }
        }

        // 3. Personal Garage & Shopping Parking Markers (Blue)
        for (int i = 0; i < (int)parkingSpots.size(); i++) {
            Vector3 mPos = parkingSpots[i].markerPos;
            SafeDrawMarker(1, mPos.x, mPos.y, mPos.z - 1.0f, 3.5f, 3.5f, 1.0f, 0, 150, 255, 150);
            if (SYSTEM::VDIST(pPos.x, pPos.y, pPos.z, mPos.x, mPos.y, mPos.z) < 3.0f && currentMenu == MENU_NONE) {
                DrawHelpText(i == 0 ? "Press ~INPUT_SPRINT~ (A) to open Shopping Parking" : "Press ~INPUT_SPRINT~ (A) to open Personal Garage");
                if (IsASprintPressed()) {
                    activeParkingIdx = i;
                    menuIndex = 0;
                    currentMenu = MENU_PARKING;
                }
            }
        }

        DrawFiveMStyleUI();
        WAIT(0);
    }
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved) {
    switch (reason) {
    case DLL_PROCESS_ATTACH:
        scriptRegister(hInstance, ScriptMain);
        break;
    case DLL_PROCESS_DETACH:
        DeletePreviewVehicle();
        if (ENTITY::DOES_ENTITY_EXIST(myListedOnlineVeh)) {
            ENTITY::SET_ENTITY_AS_MISSION_ENTITY(myListedOnlineVeh, true, true);
            ENTITY::DELETE_ENTITY(&myListedOnlineVeh);
        }
        scriptUnregister(hInstance);
        break;
    }
    return TRUE;
}
