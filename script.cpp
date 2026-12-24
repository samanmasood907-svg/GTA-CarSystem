#include "inc/natives.h"
#include "inc/types.h"
#include "inc/enums.h"
#include "inc/main.h"
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <cmath>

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

bool SafeIsEntityDead(Entity ent) {
    nativeInit(0x5F9532F3B5CC2551);
    nativePush(ent);
    nativePush(0);
    return *reinterpret_cast<BOOL*>(nativeCall()) != 0;
}

float SafeGetModelMaxSpeed(Hash model) {
    nativeInit(0xF417C2502FFFED43);
    nativePush(model);
    return *reinterpret_cast<float*>(nativeCall());
}

const char* SafeGetPlateText(Vehicle veh) {
    nativeInit(0x7CE1CCB9B293020E);
    nativePush(veh);
    return *reinterpret_cast<const char**>(nativeCall());
}

Vehicle SafeCreateVehicle(Hash model, float x, float y, float z, float heading) {
    nativeInit(0xAF35D0D2583051B0);
    nativePush(model);
    nativePush(x);
    nativePush(y);
    nativePush(z);
    nativePush(heading);
    nativePush(1);
    nativePush(1);
    nativePush(0);
    return *reinterpret_cast<Vehicle*>(nativeCall());
}

void SafeSetVehicleOnGround(Vehicle veh) {
    nativeInit(0x49733E92263139D1);
    nativePush(veh);
    nativePush(5.0f);
    nativeCall();
}

void SafeWarpPedIntoVehicle(Ped ped, Vehicle veh) {
    nativeInit(0xF75B0D629E1C063D);
    nativePush(ped);
    nativePush(veh);
    nativePush(-1);
    nativeCall();
}

void RequestNetworkControl(Entity ent) {
    nativeInit(0xB69317BF5E782347);
    nativePush(ent);
    nativeCall();
}

struct CarData {
    std::string name;
    std::string modelName;
    int price;
};

struct OwnedCar {
    std::string modelName;
    std::string displayName;
    int purchasePrice;
    bool isListedForSale;
};

struct OnlineListing {
    Vehicle vehHandle;
    std::string modelName;
    std::string displayName;
    int price;
    float topSpeed;
    float accel;
    float braking;
};

struct ParkingLocation {
    Vector3 markerPos;
    Vector3 spawnPos;
    float heading;
};

std::vector<CarData> dealershipCars = {
    {"Truffade Adder", "adder", 2500000},
    {"Pegassi Zentorno", "zentorno", 2100000},
    {"Progen T20", "t20", 3200000},
    {"Pegassi Osiris", "osiris", 2800000},
    {"Grotti X80 Proto", "prototipo", 4500000},
    {"Pfister 811", "pfister811", 2300000},
    {"Overflod Entity XF", "entityxf", 1900000},
    {"Grotti Turismo R", "turismor", 1850000},
    {"Dewbauchee Vagner", "vagner", 3600000},
    {"Ocelot Pariah", "pariah", 2400000},
    {"Benefactor Krieger", "krieger", 4800000},
    {"Progen Emerus", "emerus", 4700000},
    {"Grotti Itali GTO", "italigto", 2950000},
    {"Principe Deveste Eight", "deveste", 3400000},
    {"Truffade Thrax", "thrax", 4200000},
    {"Pegassi Tezeract", "tezeract", 4900000},
    {"Overflod Autarch", "autarch", 3100000},
    {"Pegassi Tempesta", "tempesta", 2250000},
    {"Grotti Visione", "visione", 3300000},
    {"Vapid FMJ", "fmj", 2750000},
    {"Annis RE-7B", "le7b", 3500000},
    {"Emperor ETR1", "sheava", 2900000},
    {"Bravado Banshee 900R", "banshee2", 1750000},
    {"Karin Sultan RS", "sultanrs", 1650000},
    {"Annis Elegy Retro", "elegy", 1450000},
    {"Obey 9F Cabrio", "ninef2", 1200000},
    {"Pfister Comet SR", "comet5", 1800000},
    {"Dewbauchee Massacro", "massacro", 1350000},
    {"Dinka Jester", "jester", 1300000},
    {"Grotti Carbonizzare", "carbonizzare", 1250000},
    {"Invetero Coquette", "coquette", 1150000},
    {"Vapid Dominator GTX", "dominator3", 1400000},
    {"Bravado Gauntlet Hellfire", "gauntlet4", 1600000},
    {"Imponte Duke O'Death", "dukes2", 1950000},
    {"Karin Kuruma (Armored)", "kuruma2", 1800000},
    {"HVY Insurgent", "insurgent2", 3100000},
    {"HVY Nightshark", "nightshark", 2900000},
    {"Gallivanter Baller LE", "baller3", 950000},
    {"Benefactor Dubsta 6x6", "dubsta3", 1550000},
    {"Canis Kamacho", "kamacho", 1100000},
    {"Vapid Trophy Truck", "trophytruck", 1250000},
    {"Nagasaki Shotaro", "shotaro", 2600000},
    {"Pegassi Bati 801", "bati", 450000},
    {"Shitzu Hakuchou Drag", "hakuchou2", 1350000},
    {"Pegassi Oppressor Mk II", "oppressor2", 6500000}
};

std::vector<OwnedCar> myOwnedCars;
Vehicle currentActivePersonalVeh = 0;
Vehicle myListedOnlineVeh = 0;
int myListedCarIndex = -1;

Vehicle previewVeh = 0;
int lastPreviewIndex = -1;
int activeParkingIdx = 0;

Vector3 dealershipPos = { -42.7f, -1097.5f, 26.4f };
Vector3 dealershipPreviewPos = { -47.2f, -1092.0f, 26.4f };
Vector3 dealershipRoadSpawn = { -31.5f, -1089.0f, 26.4f };

Vector3 onlineMarketPos = { -35.8f, -1101.8f, 26.4f };
Vector3 onlineDisplaySpot = { -26.5f, -1104.0f, 26.4f };

std::vector<ParkingLocation> parkingSpots = {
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
    MENU_DEALERSHIP,
    MENU_PARKING,
    MENU_ONLINE_MAIN,
    MENU_ONLINE_BUY,
    MENU_ONLINE_SELL
};

MenuState currentMenu = MENU_NONE;
int menuIndex = 0;
std::vector<OnlineListing> scannedOnlineCars;
std::string GetSaveFilePath() {
    char path[MAX_PATH];
    GetModuleFileNameA(NULL, path, MAX_PATH);
    std::string fullPath(path);
    size_t pos = fullPath.find_last_of("\\/");
    if (pos != std::string::npos) {
        return fullPath.substr(0, pos + 1) + "OneState_GarageSave.dat";
    }
    return "OneState_GarageSave.dat";
}

void SaveOwnedCars() {
    std::ofstream file(GetSaveFilePath(), std::ios::trunc);
    if (file.is_open()) {
        for (const auto& car : myOwnedCars) {
            file << car.modelName << "|" << car.displayName << "|" << car.purchasePrice << "\n";
        }
        file.flush();
        file.close();
    }
}

void LoadOwnedCars() {
    myOwnedCars.clear();
    std::ifstream file(GetSaveFilePath());
    std::string line;
    if (file.is_open()) {
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string mod, disp, pr;
            if (std::getline(ss, mod, '|') && std::getline(ss, disp, '|') && std::getline(ss, pr, '|')) {
                if (!mod.empty()) {
                    myOwnedCars.push_back({ mod, disp, std::stoi(pr), false });
                }
            }
        }
        file.close();
    }
}

void DeletePreviewVehicle() {
    if (ENTITY::DOES_ENTITY_EXIST(previewVeh)) {
        ENTITY::SET_ENTITY_AS_MISSION_ENTITY(previewVeh, true, true);
        ENTITY::DELETE_ENTITY(&previewVeh);
    }
    previewVeh = 0;
    lastPreviewIndex = -1;
}

int GetPlayerCash() {
    int val = 0;
    STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY("MP0_WALLET_BALANCE"), &val, -1);
    if (val <= 0) {
        STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY("SP0_TOTAL_CASH"), &val, -1);
    }
    return val;
}

void ModifyPlayerCash(int amount) {
    int mpVal = 0;
    Hash mpHash = GAMEPLAY::GET_HASH_KEY("MP0_WALLET_BALANCE");
    if (STATS::STAT_GET_INT(mpHash, &mpVal, -1)) {
        STATS::STAT_SET_INT(mpHash, mpVal + amount, true);
    }
    int spVal = 0;
    Hash spHash = GAMEPLAY::GET_HASH_KEY("SP0_TOTAL_CASH");
    if (STATS::STAT_GET_INT(spHash, &spVal, -1)) {
        STATS::STAT_SET_INT(spHash, spVal + amount, true);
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

void DrawRectCustom(float x, float y, float w, float h, int r, int g, int b, int a) {
    SafeDrawRect(x, y, w, h, r, g, b, a);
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

Vehicle SpawnCarClean(const char* modelName, Vector3 pos, float heading) {
    Hash model = GAMEPLAY::GET_HASH_KEY((char*)modelName);
    if (STREAMING::IS_MODEL_IN_CDIMAGE(model) && STREAMING::IS_MODEL_A_VEHICLE(model)) {
        STREAMING::REQUEST_MODEL(model);
        int timeout = 0;
        while (!STREAMING::HAS_MODEL_LOADED(model) && timeout < 150) {
            WAIT(10);
            timeout++;
        }
        if (STREAMING::HAS_MODEL_LOADED(model)) {
            GAMEPLAY::CLEAR_AREA_OF_VEHICLES(pos.x, pos.y, pos.z, 4.5f, false, false, false, false, false, false);
            Vehicle veh = SafeCreateVehicle(model, pos.x, pos.y, pos.z + 0.3f, heading);
            ENTITY::SET_ENTITY_AS_MISSION_ENTITY(veh, true, true);
            SafeSetVehicleOnGround(veh);
            VEHICLE::SET_VEHICLE_DOORS_LOCKED(veh, 1);
            VEHICLE::SET_VEHICLE_ENGINE_ON(veh, true, true, false);
            STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(model);
            return veh;
        }
    }
    return 0;
}

void UpdateDealershipPreview(int index) {
    if (index == lastPreviewIndex && ENTITY::DOES_ENTITY_EXIST(previewVeh)) {
        float h = ENTITY::GET_ENTITY_HEADING(previewVeh);
        ENTITY::SET_ENTITY_HEADING(previewVeh, h + 0.5f);
        return;
    }

    DeletePreviewVehicle();
    lastPreviewIndex = index;
    CarData& car = dealershipCars[index];
    previewVeh = SpawnCarClean(car.modelName.c_str(), dealershipPreviewPos, 150.0f);
    if (ENTITY::DOES_ENTITY_EXIST(previewVeh)) {
        VEHICLE::SET_VEHICLE_DOORS_LOCKED(previewVeh, 2);
        ENTITY::FREEZE_ENTITY_POSITION(previewVeh, true);
    }
}

void CheckIfMyCarWasSold() {
    if (myListedCarIndex >= 0 && myListedCarIndex < (int)myOwnedCars.size() && myListedOnlineVeh != 0) {
        if (ENTITY::DOES_ENTITY_EXIST(myListedOnlineVeh)) {
            const char* plate = SafeGetPlateText(myListedOnlineVeh);
            std::string pStr(plate ? plate : "");
            if (pStr == "SOLD") {
                int earned = myOwnedCars[myListedCarIndex].purchasePrice;
                ModifyPlayerCash(earned);
                myOwnedCars.erase(myOwnedCars.begin() + myListedCarIndex);
                SaveOwnedCars();
                myListedOnlineVeh = 0;
                myListedCarIndex = -1;
                ShowNotification("~g~Your vehicle was sold on the Online Market! Cash received.");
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
        if (ENTITY::DOES_ENTITY_EXIST(veh) && veh != previewVeh && veh != myListedOnlineVeh) {
            Vector3 vPos = ENTITY::GET_ENTITY_COORDS(veh, true);
            float dist = SYSTEM::VDIST(vPos.x, vPos.y, vPos.z, onlineMarketPos.x, onlineMarketPos.y, onlineMarketPos.z);
            if (dist < 50.0f) {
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

                    int price = 1500000;
                    try {
                        std::string numPart = plateStr.substr(4);
                        int val = std::stoi(numPart);
                        if (val > 0) price = val * 100000;
                    } catch (...) {}

                    float speed = SafeGetModelMaxSpeed(model) * 2.23694f;
                    float accel = VEHICLE::GET_VEHICLE_MODEL_ACCELERATION(model) * 100.0f;
                    float brake = VEHICLE::GET_VEHICLE_MODEL_MAX_BRAKING(model) * 50.0f;

                    scannedOnlineCars.push_back({ veh, foundModel, foundName, price, speed, accel, brake });
                }
            }
        }
    }
}

void SetupBlips() {
    Blip dealerBlip = UI::ADD_BLIP_FOR_COORD(dealershipPos.x, dealershipPos.y, dealershipPos.z);
    UI::SET_BLIP_SPRITE(dealerBlip, 225);
    UI::SET_BLIP_COLOUR(dealerBlip, 2);
    UI::SET_BLIP_AS_SHORT_RANGE(dealerBlip, true);
    UI::BEGIN_TEXT_COMMAND_SET_BLIP_NAME("STRING");
    SafeAddTextComponent("SHADAXU Dealership & Market");
    UI::END_TEXT_COMMAND_SET_BLIP_NAME(dealerBlip);

    for (const auto& spot : parkingSpots) {
        Blip pBlip = UI::ADD_BLIP_FOR_COORD(spot.markerPos.x, spot.markerPos.y, spot.markerPos.z);
        UI::SET_BLIP_SPRITE(pBlip, 357);
        UI::SET_BLIP_COLOUR(pBlip, 3);
        UI::SET_BLIP_AS_SHORT_RANGE(pBlip, true);
        UI::BEGIN_TEXT_COMMAND_SET_BLIP_NAME("STRING");
        SafeAddTextComponent("Personal Garage");
        UI::END_TEXT_COMMAND_SET_BLIP_NAME(pBlip);
    }
}
bool IsDownButtonPressed() {
    return CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 173) ||
           CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 187) ||
           CONTROLS::IS_CONTROL_JUST_PRESSED(0, 173) ||
           CONTROLS::IS_CONTROL_JUST_PRESSED(0, 187);
}

void DrawFiveMStyleUI() {
    if (currentMenu == MENU_NONE) return;

    CONTROLS::DISABLE_CONTROL_ACTION(0, 21, true);
    CONTROLS::DISABLE_CONTROL_ACTION(0, 22, true);
    CONTROLS::DISABLE_CONTROL_ACTION(0, 173, true);
    CONTROLS::DISABLE_CONTROL_ACTION(0, 187, true);
    CONTROLS::DISABLE_CONTROL_ACTION(0, 172, true);

    float menuX = 0.16f;
    float menuY = 0.68f;
    DrawRectCustom(menuX, menuY, 0.28f, 0.54f, 15, 18, 25, 235);
    DrawRectCustom(menuX, 0.42f, 0.28f, 0.06f, 0, 140, 255, 255);

    // ناونیشانی سەرەکی SHADAXU لە سەرووی هەموو مینیوەکان
    DrawTextCustom("SHADAXU", menuX, 0.402f, 0.55f, 255, 255, 255, 255, true);

    int cash = GetPlayerCash();
    std::string cashText = "Cash: $" + std::to_string(cash);
    DrawTextCustom(cashText.c_str(), 0.03f, 0.485f, 0.38f, 100, 255, 100, 255);
    DrawTextCustom("[A] Select   |   [Down] Next   |   [X] Close", 0.03f, 0.91f, 0.31f, 220, 220, 220, 255);

    if (currentMenu == MENU_DEALERSHIP) {
        DrawTextCustom("CAR DEALERSHIP", menuX, 0.455f, 0.40f, 0, 200, 255, 255, true);
        UpdateDealershipPreview(menuIndex);

        int maxItems = (int)dealershipCars.size();
        int startIdx = (menuIndex / 7) * 7;

        for (int i = startIdx; i < startIdx + 7 && i < maxItems; i++) {
            float yPos = 0.53f + ((i - startIdx) * 0.048f);
            if (i == menuIndex) DrawRectCustom(menuX, yPos + 0.015f, 0.26f, 0.042f, 0, 140, 255, 200);
            std::string label = dealershipCars[i].name + " - $" + std::to_string(dealershipCars[i].price);
            DrawTextCustom(label.c_str(), 0.04f, yPos, 0.35f, 255, 255, 255, 255);
        }

        CarData& selCar = dealershipCars[menuIndex];
        Hash mHash = GAMEPLAY::GET_HASH_KEY((char*)selCar.modelName.c_str());
        int spd = (int)(SafeGetModelMaxSpeed(mHash) * 2.23694f);
        int acc = (int)(VEHICLE::GET_VEHICLE_MODEL_ACCELERATION(mHash) * 100.0f);
        int brk = (int)(VEHICLE::GET_VEHICLE_MODEL_MAX_BRAKING(mHash) * 50.0f);

        DrawRectCustom(0.84f, 0.70f, 0.22f, 0.28f, 15, 18, 25, 230);
        DrawTextCustom(selCar.name.c_str(), 0.84f, 0.57f, 0.46f, 0, 200, 255, 255, true);
        DrawTextCustom(("Price: $" + std::to_string(selCar.price)).c_str(), 0.74f, 0.63f, 0.40f, 100, 255, 100, 255);
        DrawTextCustom(("Top Speed: " + std::to_string(spd) + " MPH").c_str(), 0.74f, 0.68f, 0.38f, 255, 255, 255, 255);
        DrawTextCustom(("Acceleration: " + std::to_string(acc) + "%").c_str(), 0.74f, 0.73f, 0.38f, 255, 255, 255, 255);
        DrawTextCustom(("Braking: " + std::to_string(brk) + "%").c_str(), 0.74f, 0.78f, 0.38f, 255, 255, 255, 255);

        if (IsDownButtonPressed()) {
            menuIndex = (menuIndex + 1) % maxItems;
        }
        if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 21)) {
            if (cash >= selCar.price) {
                DeletePreviewVehicle();
                ModifyPlayerCash(-selCar.price);
                myOwnedCars.push_back({ selCar.modelName, selCar.name, selCar.price, false });
                SaveOwnedCars();

                if (ENTITY::DOES_ENTITY_EXIST(currentActivePersonalVeh)) {
                    ENTITY::SET_ENTITY_AS_MISSION_ENTITY(currentActivePersonalVeh, true, true);
                    ENTITY::DELETE_ENTITY(&currentActivePersonalVeh);
                }

                Vehicle v = SpawnCarClean(selCar.modelName.c_str(), dealershipRoadSpawn, 340.0f);
                if (ENTITY::DOES_ENTITY_EXIST(v)) {
                    SafeWarpPedIntoVehicle(PLAYER::PLAYER_PED_ID(), v);
                    currentActivePersonalVeh = v;
                }
                ShowNotification("~g~Vehicle purchased and saved to your garage!");
                currentMenu = MENU_NONE;
            } else {
                ShowNotification("~r~Insufficient cash!");
            }
        }
    }
    else if (currentMenu == MENU_PARKING) {
        DrawTextCustom("PERSONAL GARAGE", menuX, 0.455f, 0.40f, 0, 200, 255, 255, true);
        if (myOwnedCars.empty()) {
            DrawTextCustom("You do not own any vehicles!", menuX, 0.62f, 0.40f, 255, 100, 100, 255, true);
        } else {
            int maxItems = (int)myOwnedCars.size();
            int startIdx = (menuIndex / 7) * 7;
            for (int i = startIdx; i < startIdx + 7 && i < maxItems; i++) {
                float yPos = 0.53f + ((i - startIdx) * 0.048f);
                if (i == menuIndex) DrawRectCustom(menuX, yPos + 0.015f, 0.26f, 0.042f, 0, 140, 255, 200);
                std::string title = myOwnedCars[i].displayName;
                if (myOwnedCars[i].isListedForSale) title += " [FOR SALE]";
                DrawTextCustom(title.c_str(), 0.04f, yPos, 0.36f, 255, myOwnedCars[i].isListedForSale ? 180 : 255, myOwnedCars[i].isListedForSale ? 50 : 255, 255);
            }

            if (IsDownButtonPressed()) {
                menuIndex = (menuIndex + 1) % maxItems;
            }
            if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 21)) {
                OwnedCar& chosen = myOwnedCars[menuIndex];
                if (chosen.isListedForSale) {
                    ShowNotification("~r~This vehicle is currently listed for sale! Cancel sale to spawn.");
                } else {
                    bool canSpawn = true;
                    if (ENTITY::DOES_ENTITY_EXIST(currentActivePersonalVeh)) {
                        bool isDead = SafeIsEntityDead(currentActivePersonalVeh) || !VEHICLE::IS_VEHICLE_DRIVEABLE(currentActivePersonalVeh, false);
                        Vector3 vPos = ENTITY::GET_ENTITY_COORDS(currentActivePersonalVeh, true);
                        Vector3 pPos = ENTITY::GET_ENTITY_COORDS(PLAYER::PLAYER_PED_ID(), true);
                        float dist = SYSTEM::VDIST(vPos.x, vPos.y, vPos.z, pPos.x, pPos.y, pPos.z);
                        if (!isDead && dist < 150.0f) {
                            canSpawn = false;
                            ShowNotification("~y~Your personal vehicle is already nearby!");
                        } else {
                            ENTITY::SET_ENTITY_AS_MISSION_ENTITY(currentActivePersonalVeh, true, true);
                            ENTITY::DELETE_ENTITY(&currentActivePersonalVeh);
                        }
                    }
                    if (canSpawn) {
                        ParkingLocation& pLoc = parkingSpots[activeParkingIdx];
                        Vehicle v = SpawnCarClean(chosen.modelName.c_str(), pLoc.spawnPos, pLoc.heading);
                        if (ENTITY::DOES_ENTITY_EXIST(v)) {
                            SafeWarpPedIntoVehicle(PLAYER::PLAYER_PED_ID(), v);
                            currentActivePersonalVeh = v;
                            ShowNotification("~g~Personal vehicle spawned!");
                        }
                        currentMenu = MENU_NONE;
                    }
                }
            }
        }
    }
    else if (currentMenu == MENU_ONLINE_MAIN) {
        DrawTextCustom("ONLINE CAR MARKET", menuX, 0.455f, 0.40f, 0, 200, 255, 255, true);
        const char* options[3] = {
            "1. Buy Online Vehicles",
            "2. Sell Vehicle Online",
            "3. Cancel Active Sale"
        };
        for (int i = 0; i < 3; i++) {
            float yPos = 0.55f + (i * 0.055f);
            if (i == menuIndex) DrawRectCustom(menuX, yPos + 0.015f, 0.26f, 0.045f, 0, 140, 255, 200);
            DrawTextCustom(options[i], 0.04f, yPos, 0.38f, 255, 255, 255, 255);
        }
        if (IsDownButtonPressed()) {
            menuIndex = (menuIndex + 1) % 3;
        }
        if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 21)) {
            if (menuIndex == 0) {
                ScanOnlineMarketCars();
                menuIndex = 0;
                currentMenu = MENU_ONLINE_BUY;
            } else if (menuIndex == 1) {
                menuIndex = 0;
                currentMenu = MENU_ONLINE_SELL;
            } else {
                if (myListedCarIndex >= 0 && myListedCarIndex < (int)myOwnedCars.size()) {
                    myOwnedCars[myListedCarIndex].isListedForSale = false;
                    if (ENTITY::DOES_ENTITY_EXIST(myListedOnlineVeh)) {
                        ENTITY::SET_ENTITY_AS_MISSION_ENTITY(myListedOnlineVeh, true, true);
                        ENTITY::DELETE_ENTITY(&myListedOnlineVeh);
                    }
                    myListedOnlineVeh = 0;
                    myListedCarIndex = -1;
                    ShowNotification("~y~Sale canceled! Vehicle returned to your garage.");
                    currentMenu = MENU_NONE;
                } else {
                    ShowNotification("~r~You have no active vehicle listed for sale!");
                }
            }
        }
    }
    else if (currentMenu == MENU_ONLINE_BUY) {
        DrawTextCustom("BUY ONLINE VEHICLES", menuX, 0.455f, 0.40f, 0, 200, 255, 255, true);
        if (scannedOnlineCars.empty()) {
            DrawTextCustom("No vehicles listed for sale!", menuX, 0.62f, 0.38f, 255, 150, 100, 255, true);
        } else {
            int maxItems = (int)scannedOnlineCars.size();
            for (int i = 0; i < maxItems; i++) {
                float yPos = 0.53f + (i * 0.048f);
                if (i == menuIndex) DrawRectCustom(menuX, yPos + 0.015f, 0.26f, 0.042f, 0, 140, 255, 200);
                std::string label = scannedOnlineCars[i].displayName + " - $" + std::to_string(scannedOnlineCars[i].price);
                DrawTextCustom(label.c_str(), 0.04f, yPos, 0.36f, 255, 255, 255, 255);
            }

            OnlineListing& item = scannedOnlineCars[menuIndex];
            DrawRectCustom(0.84f, 0.70f, 0.22f, 0.28f, 15, 18, 25, 230);
            DrawTextCustom(item.displayName.c_str(), 0.84f, 0.57f, 0.46f, 0, 200, 255, 255, true);
            DrawTextCustom(("Price: $" + std::to_string(item.price)).c_str(), 0.74f, 0.63f, 0.40f, 100, 255, 100, 255);
            DrawTextCustom(("Top Speed: " + std::to_string((int)item.topSpeed) + " MPH").c_str(), 0.74f, 0.68f, 0.38f, 255, 255, 255, 255);
            DrawTextCustom(("Acceleration: " + std::to_string((int)item.accel) + "%").c_str(), 0.74f, 0.73f, 0.38f, 255, 255, 255, 255);
            DrawTextCustom(("Braking: " + std::to_string((int)item.braking) + "%").c_str(), 0.74f, 0.78f, 0.38f, 255, 255, 255, 255);

            if (IsDownButtonPressed()) {
                menuIndex = (menuIndex + 1) % maxItems;
            }
            if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 21)) {
                if (cash >= item.price) {
                    ModifyPlayerCash(-item.price);
                    myOwnedCars.push_back({ item.modelName, item.displayName, item.price, false });
                    SaveOwnedCars();

                    RequestNetworkControl(item.vehHandle);
                    VEHICLE::SET_VEHICLE_NUMBER_PLATE_TEXT(item.vehHandle, "SOLD");
                    VEHICLE::SET_VEHICLE_DOORS_LOCKED(item.vehHandle, 1);
                    ENTITY::FREEZE_ENTITY_POSITION(item.vehHandle, false);
                    SafeWarpPedIntoVehicle(PLAYER::PLAYER_PED_ID(), item.vehHandle);
                    currentActivePersonalVeh = item.vehHandle;

                    ShowNotification("~g~Online vehicle purchased and saved to your garage!");
                    currentMenu = MENU_NONE;
                } else {
                    ShowNotification("~r~Insufficient cash!");
                }
            }
        }
    }
    else if (currentMenu == MENU_ONLINE_SELL) {
        DrawTextCustom("SELL VEHICLE ONLINE", menuX, 0.455f, 0.40f, 0, 200, 255, 255, true);
        if (myOwnedCars.empty()) {
            DrawTextCustom("You have no vehicles to sell!", menuX, 0.62f, 0.38f, 255, 100, 100, 255, true);
        } else {
            int maxItems = (int)myOwnedCars.size();
            for (int i = 0; i < maxItems; i++) {
                float yPos = 0.53f + (i * 0.048f);
                if (i == menuIndex) DrawRectCustom(menuX, yPos + 0.015f, 0.26f, 0.042f, 0, 140, 255, 200);
                std::string label = myOwnedCars[i].displayName + " ($" + std::to_string(myOwnedCars[i].purchasePrice) + ")";
                DrawTextCustom(label.c_str(), 0.04f, yPos, 0.36f, 255, 255, 255, 255);
            }
            if (IsDownButtonPressed()) {
                menuIndex = (menuIndex + 1) % maxItems;
            }
            if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 21)) {
                if (myListedCarIndex != -1) {
                    ShowNotification("~r~You already have a vehicle listed for sale!");
                } else {
                    OwnedCar& carToSell = myOwnedCars[menuIndex];
                    if (ENTITY::DOES_ENTITY_EXIST(currentActivePersonalVeh)) {
                        ENTITY::SET_ENTITY_AS_MISSION_ENTITY(currentActivePersonalVeh, true, true);
                        ENTITY::DELETE_ENTITY(&currentActivePersonalVeh);
                    }
                    Vehicle v = SpawnCarClean(carToSell.modelName.c_str(), onlineDisplaySpot, 160.0f);
                    int priceUnits = carToSell.purchasePrice / 100000;
                    std::string plateCode = "SALE" + std::to_string(priceUnits);
                    VEHICLE::SET_VEHICLE_NUMBER_PLATE_TEXT(v, (char*)plateCode.c_str());
                    VEHICLE::SET_VEHICLE_DOORS_LOCKED(v, 2);
                    ENTITY::FREEZE_ENTITY_POSITION(v, true);

                    carToSell.isListedForSale = true;
                    myListedOnlineVeh = v;
                    myListedCarIndex = menuIndex;

                    ShowNotification("~g~Vehicle listed for sale! Cash will be added once bought.");
                    currentMenu = MENU_NONE;
                }
            }
        }
    }

    if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 22)) {
        DeletePreviewVehicle();
        currentMenu = MENU_NONE;
    }
}

void ScriptMain() {
    LoadOwnedCars();
    SetupBlips();

    while (true) {
        CheckIfMyCarWasSold();

        // واژۆی هەمیشەیی لە سووچی خوارەوەی شاشە
        DrawTextCustom("By.Malo", 0.94f, 0.955f, 0.38f, 255, 255, 255, 190, true);

        Ped playerPed = PLAYER::PLAYER_PED_ID();
        Vector3 pPos = ENTITY::GET_ENTITY_COORDS(playerPed, true);

        GRAPHICS::DRAW_MARKER(1, dealershipPos.x, dealershipPos.y, dealershipPos.z - 1.0f, 0, 0, 0, 0, 0, 0, 3.0f, 3.0f, 1.0f, 0, 255, 0, 150, false, true, 2, false, nullptr, nullptr, false);
        if (SYSTEM::VDIST(pPos.x, pPos.y, pPos.z, dealershipPos.x, dealershipPos.y, dealershipPos.z) < 2.5f && currentMenu == MENU_NONE) {
            DrawHelpText("Press ~INPUT_SPRINT~ (A) to open Car Dealership");
            if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 21)) {
                menuIndex = 0;
                currentMenu = MENU_DEALERSHIP;
            }
        }

        GRAPHICS::DRAW_MARKER(1, onlineMarketPos.x, onlineMarketPos.y, onlineMarketPos.z - 1.0f, 0, 0, 0, 0, 0, 0, 3.0f, 3.0f, 1.0f, 255, 200, 0, 150, false, true, 2, false, nullptr, nullptr, false);
        if (SYSTEM::VDIST(pPos.x, pPos.y, pPos.z, onlineMarketPos.x, onlineMarketPos.y, onlineMarketPos.z) < 2.5f && currentMenu == MENU_NONE) {
            DrawHelpText("Press ~INPUT_SPRINT~ (A) to open Online Car Market");
            if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 21)) {
                menuIndex = 0;
                currentMenu = MENU_ONLINE_MAIN;
            }
        }

        for (int i = 0; i < (int)parkingSpots.size(); i++) {
            Vector3 mPos = parkingSpots[i].markerPos;
            GRAPHICS::DRAW_MARKER(1, mPos.x, mPos.y, mPos.z - 1.0f, 0, 0, 0, 0, 0, 0, 3.5f, 3.5f, 1.0f, 0, 150, 255, 150, false, true, 2, false, nullptr, nullptr, false);
            if (SYSTEM::VDIST(pPos.x, pPos.y, pPos.z, mPos.x, mPos.y, mPos.z) < 3.0f && currentMenu == MENU_NONE) {
                DrawHelpText("Press ~INPUT_SPRINT~ (A) to open Personal Garage");
                if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 21)) {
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
        scriptUnregister(hInstance);
        break;
    }
    return TRUE;
}
