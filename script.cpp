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

void SafeDrawSprite(const char* dict, const char* name, float x, float y, float w, float h, float rot, int r, int g, int b, int a) {
    nativeInit(0xE7FFAE5EBF23D890);
    nativePush(dict);
    nativePush(name);
    nativePush(x);
    nativePush(y);
    nativePush(w);
    nativePush(h);
    nativePush(rot);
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
    nativePush(0);
    nativePush(0);
    return *reinterpret_cast<Vehicle*>(nativeCall());
}

void SafeSetVehicleOnGround(Vehicle veh) {
    nativeInit(0x49733E92263139D1);
    nativePush(veh);
    nativePush(5.0f);
    nativeCall();
}

struct CarData {
    std::string name;
    std::string modelName;
    int price;
    std::string txd;
    std::string txn;
};

struct OwnedCar {
    std::string modelName;
    std::string displayName;
    int purchasePrice;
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

std::vector<CarData> dealershipCars = {
    {"Truffade Adder", "adder", 2500000, "candc_default", "adder"},
    {"Pegassi Zentorno", "zentorno", 2100000, "lgm_dlc_business2", "zentorno"},
    {"Progen T20", "t20", 3200000, "lgm_dlc_luxe", "t20"},
    {"Pegassi Osiris", "osiris", 2800000, "lgm_dlc_luxe", "osiris"},
    {"Grotti X80 Proto", "prototipo", 4500000, "lgm_dlc_executive1", "prototipo"},
    {"Pfister 811", "pfister811", 2300000, "lgm_dlc_executive1", "pfister811"},
    {"Overflod Entity XF", "entityxf", 1900000, "lgm_default", "entityxf"},
    {"Grotti Turismo R", "turismor", 1850000, "lgm_dlc_business", "turismor"},
    {"Dewbauchee Vagner", "vagner", 3600000, "lgm_dlc_gunrunning", "vagner"},
    {"Ocelot Pariah", "pariah", 2400000, "lgm_dlc_xmas2017", "pariah"},
    {"Pegassi Oppressor Mk II", "oppressor2", 6500000, "candc_battle", "oppressor2"},
    {"Bravado Banshee 900R", "banshee2", 1750000, "lgm_dlc_jan2016", "banshee2"},
    {"Karin Kuruma (Armored)", "kuruma2", 1500000, "sssa_dlc_heist", "kuruma2"},
    {"Insurgent Pick-Up", "insurgent", 3100000, "candc_default", "insurgent"},
    {"Benefactor Krieger", "krieger", 4800000, "lgm_dlc_vinewood", "krieger"},
    {"Progen Emerus", "emerus", 4700000, "lgm_dlc_vinewood", "emerus"},
    {"Grotti Itali GTO", "italigto", 2950000, "lgm_dlc_arena", "italigto"},
    {"Principe Deveste Eight", "deveste", 3400000, "lgm_dlc_arena", "deveste"},
    {"Pegassi Toreador", "toreador", 5200000, "candc_heist4", "toreador"},
    {"Ubermacht Cypher", "cypher", 2200000, "lgm_dlc_tuner", "cypher"}
};

std::vector<OwnedCar> myOwnedCars;
Vehicle currentActivePersonalVeh = 0;

Vector3 dealershipPos = { -42.7f, -1097.5f, 26.4f };
Vector3 onlineMarketPos = { -783.4f, -212.3f, 37.1f };
Vector3 onlineDisplaySpot = { -791.2f, -217.5f, 37.1f };
std::vector<Vector3> parkingSpots = {
    { 215.8f, -810.1f, 30.7f },
    { -340.5f, 265.8f, 85.6f },
    { -1184.3f, -1509.6f, 4.3f },
    { 1737.5f, 3710.2f, 34.1f }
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

void SaveOwnedCars() {
    std::ofstream file("MyGarageCars.txt");
    if (file.is_open()) {
        for (const auto& car : myOwnedCars) {
            file << car.modelName << "|" << car.displayName << "|" << car.purchasePrice << "\n";
        }
        file.close();
    }
}

void LoadOwnedCars() {
    myOwnedCars.clear();
    std::ifstream file("MyGarageCars.txt");
    std::string line;
    if (file.is_open()) {
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string mod, disp, pr;
            if (std::getline(ss, mod, '|') && std::getline(ss, disp, '|') && std::getline(ss, pr, '|')) {
                myOwnedCars.push_back({ mod, disp, std::stoi(pr) });
            }
        }
        file.close();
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

void ScanOnlineMarketCars() {
    scannedOnlineCars.clear();
    const int arrSize = 1024;
    Vehicle vehicles[arrSize];
    int count = worldGetAllVehicles(vehicles, arrSize);

    for (int i = 0; i < count; i++) {
        Vehicle veh = vehicles[i];
        if (ENTITY::DOES_ENTITY_EXIST(veh)) {
            Vector3 vPos = ENTITY::GET_ENTITY_COORDS(veh, true);
            float dist = SYSTEM::VDIST(vPos.x, vPos.y, vPos.z, onlineMarketPos.x, onlineMarketPos.y, onlineMarketPos.z);
            if (dist < 40.0f) {
                const char* plate = SafeGetPlateText(veh);
                std::string plateStr(plate ? plate : "");
                if (plateStr.find("SALE") != std::string::npos) {
                    Hash model = ENTITY::GET_ENTITY_MODEL(veh);
                    const char* dName = VEHICLE::GET_DISPLAY_NAME_FROM_VEHICLE_MODEL(model);
                    std::string dispName(dName ? dName : "CAR");
                    int price = 1500000;
                    try {
                        std::string numPart = plateStr.substr(4);
                        int val = std::stoi(numPart);
                        if (val > 0) price = val * 100000;
                    } catch (...) {}

                    float speed = SafeGetModelMaxSpeed(model) * 2.23694f;
                    float accel = VEHICLE::GET_VEHICLE_MODEL_ACCELERATION(model) * 100.0f;
                    float brake = VEHICLE::GET_VEHICLE_MODEL_MAX_BRAKING(model) * 50.0f;

                    scannedOnlineCars.push_back({ veh, dispName, dispName, price, speed, accel, brake });
                }
            }
        }
    }
}

Vehicle SpawnCarAtPos(const char* modelName, Vector3 pos, float heading) {
    Hash model = GAMEPLAY::GET_HASH_KEY((char*)modelName);
    if (STREAMING::IS_MODEL_IN_CDIMAGE(model) && STREAMING::IS_MODEL_A_VEHICLE(model)) {
        STREAMING::REQUEST_MODEL(model);
        int timeout = 0;
        while (!STREAMING::HAS_MODEL_LOADED(model) && timeout < 100) {
            WAIT(10);
            timeout++;
        }
        if (STREAMING::HAS_MODEL_LOADED(model)) {
            Vehicle veh = SafeCreateVehicle(model, pos.x, pos.y, pos.z, heading);
            SafeSetVehicleOnGround(veh);
            STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(model);
            return veh;
        }
    }
    return 0;
}

void SetupBlips() {
    Blip dealerBlip = UI::ADD_BLIP_FOR_COORD(dealershipPos.x, dealershipPos.y, dealershipPos.z);
    UI::SET_BLIP_SPRITE(dealerBlip, 225);
    UI::SET_BLIP_COLOUR(dealerBlip, 2);
    UI::SET_BLIP_AS_SHORT_RANGE(dealerBlip, true);
    UI::BEGIN_TEXT_COMMAND_SET_BLIP_NAME("STRING");
    SafeAddTextComponent("Car Dealership");
    UI::END_TEXT_COMMAND_SET_BLIP_NAME(dealerBlip);

    Blip onlineBlip = UI::ADD_BLIP_FOR_COORD(onlineMarketPos.x, onlineMarketPos.y, onlineMarketPos.z);
    UI::SET_BLIP_SPRITE(onlineBlip, 523);
    UI::SET_BLIP_COLOUR(onlineBlip, 5);
    UI::SET_BLIP_AS_SHORT_RANGE(onlineBlip, true);
    UI::BEGIN_TEXT_COMMAND_SET_BLIP_NAME("STRING");
    SafeAddTextComponent("Online Car Market");
    UI::END_TEXT_COMMAND_SET_BLIP_NAME(onlineBlip);

    for (const auto& spot : parkingSpots) {
        Blip pBlip = UI::ADD_BLIP_FOR_COORD(spot.x, spot.y, spot.z);
        UI::SET_BLIP_SPRITE(pBlip, 357);
        UI::SET_BLIP_COLOUR(pBlip, 3);
        UI::SET_BLIP_AS_SHORT_RANGE(pBlip, true);
        UI::BEGIN_TEXT_COMMAND_SET_BLIP_NAME("STRING");
        SafeAddTextComponent("Personal Parking");
        UI::END_TEXT_COMMAND_SET_BLIP_NAME(pBlip);
    }
}
void DrawFiveMStyleUI() {
    if (currentMenu == MENU_NONE) return;

    CONTROLS::DISABLE_CONTROL_ACTION(0, 21, true);
    CONTROLS::DISABLE_CONTROL_ACTION(0, 22, true);
    CONTROLS::DISABLE_CONTROL_ACTION(0, 173, true);
    CONTROLS::DISABLE_CONTROL_ACTION(0, 172, true);

    DrawRectCustom(0.18f, 0.35f, 0.28f, 0.55f, 15, 15, 20, 230);
    DrawRectCustom(0.18f, 0.10f, 0.28f, 0.06f, 0, 150, 255, 255);

    int cash = GetPlayerCash();
    std::string cashText = "Cash: $" + std::to_string(cash);
    DrawTextCustom(cashText.c_str(), 0.05f, 0.14f, 0.42f, 100, 255, 100, 255);
    DrawTextCustom("[A/Sprint] Select  |  [Down] Next  |  [X/Jump] Close", 0.05f, 0.59f, 0.32f, 200, 200, 200, 255);

    if (currentMenu == MENU_DEALERSHIP) {
        DrawTextCustom("CAR DEALERSHIP", 0.18f, 0.08f, 0.55f, 255, 255, 255, 255, true);
        int maxItems = (int)dealershipCars.size();
        int startIdx = (menuIndex / 8) * 8;

        for (int i = startIdx; i < startIdx + 8 && i < maxItems; i++) {
            float yPos = 0.19f + ((i - startIdx) * 0.045f);
            if (i == menuIndex) DrawRectCustom(0.18f, yPos + 0.015f, 0.26f, 0.04f, 0, 150, 255, 180);
            std::string label = dealershipCars[i].name + " - $" + std::to_string(dealershipCars[i].price);
            DrawTextCustom(label.c_str(), 0.06f, yPos, 0.38f, 255, 255, 255, 255);
        }

        CarData& selCar = dealershipCars[menuIndex];
        DrawRectCustom(0.45f, 0.28f, 0.22f, 0.35f, 20, 20, 25, 235);
        GRAPHICS::REQUEST_STREAMED_TEXTURE_DICT((char*)selCar.txd.c_str(), false);
        if (GRAPHICS::HAS_STREAMED_TEXTURE_DICT_LOADED((char*)selCar.txd.c_str())) {
            SafeDrawSprite(selCar.txd.c_str(), selCar.txn.c_str(), 0.45f, 0.21f, 0.20f, 0.16f, 0.0f, 255, 255, 255, 255);
        }
        DrawTextCustom(selCar.name.c_str(), 0.45f, 0.31f, 0.48f, 255, 255, 255, 255, true);
        std::string pStr = "Price: $" + std::to_string(selCar.price);
        DrawTextCustom(pStr.c_str(), 0.35f, 0.36f, 0.42f, 100, 255, 100, 255);

        if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 173)) menuIndex = (menuIndex + 1) % maxItems;
        if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 21)) {
            if (cash >= selCar.price) {
                ModifyPlayerCash(-selCar.price);
                myOwnedCars.push_back({ selCar.modelName, selCar.name, selCar.price });
                SaveOwnedCars();
                Vector3 spawnOut = { -31.5f, -1090.2f, 26.4f };
                Vehicle v = SpawnCarAtPos(selCar.modelName.c_str(), spawnOut, 340.0f);
                PED::SET_PED_INTO_VEHICLE(PLAYER::PLAYER_PED_ID(), v, -1);
                currentActivePersonalVeh = v;
                ShowNotification("~g~Sayarakay ba sarkawtwe krya!");
                currentMenu = MENU_NONE;
            } else {
                ShowNotification("~r~Paray tawawt nya!");
            }
        }
    }
    else if (currentMenu == MENU_PARKING) {
        DrawTextCustom("PERSONAL PARKING", 0.18f, 0.08f, 0.55f, 255, 255, 255, 255, true);
        if (myOwnedCars.empty()) {
            DrawTextCustom("Hich sayarayakt nakrywa!", 0.18f, 0.28f, 0.45f, 255, 100, 100, 255, true);
        } else {
            int maxItems = (int)myOwnedCars.size();
            int startIdx = (menuIndex / 8) * 8;
            for (int i = startIdx; i < startIdx + 8 && i < maxItems; i++) {
                float yPos = 0.19f + ((i - startIdx) * 0.045f);
                if (i == menuIndex) DrawRectCustom(0.18f, yPos + 0.015f, 0.26f, 0.04f, 0, 150, 255, 180);
                DrawTextCustom(myOwnedCars[i].displayName.c_str(), 0.06f, yPos, 0.40f, 255, 255, 255, 255);
            }

            if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 173)) menuIndex = (menuIndex + 1) % maxItems;
            if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 21)) {
                OwnedCar& chosen = myOwnedCars[menuIndex];
                bool canSpawn = true;
                if (ENTITY::DOES_ENTITY_EXIST(currentActivePersonalVeh)) {
                    bool isDead = SafeIsEntityDead(currentActivePersonalVeh) || !VEHICLE::IS_VEHICLE_DRIVEABLE(currentActivePersonalVeh, false);
                    Vector3 vPos = ENTITY::GET_ENTITY_COORDS(currentActivePersonalVeh, true);
                    Vector3 pPos = ENTITY::GET_ENTITY_COORDS(PLAYER::PLAYER_PED_ID(), true);
                    float dist = SYSTEM::VDIST(vPos.x, vPos.y, vPos.z, pPos.x, pPos.y, pPos.z);
                    if (!isDead && dist < 150.0f) {
                        canSpawn = false;
                        ShowNotification("~y~Sayarakay xot la nziktaya u nataqiawatawa!");
                    } else {
                        ENTITY::DELETE_ENTITY(&currentActivePersonalVeh);
                    }
                }
                if (canSpawn) {
                    Vector3 pPos = ENTITY::GET_ENTITY_COORDS(PLAYER::PLAYER_PED_ID(), true);
                    float heading = ENTITY::GET_ENTITY_HEADING(PLAYER::PLAYER_PED_ID());
                    Vehicle v = SpawnCarAtPos(chosen.modelName.c_str(), pPos, heading);
                    PED::SET_PED_INTO_VEHICLE(PLAYER::PLAYER_PED_ID(), v, -1);
                    currentActivePersonalVeh = v;
                    ShowNotification("~g~Sayarakay xot Spawn krayawa!");
                    currentMenu = MENU_NONE;
                }
            }
        }
    }
    else if (currentMenu == MENU_ONLINE_MAIN) {
        DrawTextCustom("ONLINE CAR MARKET", 0.18f, 0.08f, 0.55f, 255, 255, 255, 255, true);
        const char* options[2] = { "1. Krini Sayaray Online (Buy)", "2. Froshtni Sayara la Online (Sell)" };
        for (int i = 0; i < 2; i++) {
            float yPos = 0.22f + (i * 0.06f);
            if (i == menuIndex) DrawRectCustom(0.18f, yPos + 0.015f, 0.26f, 0.045f, 0, 150, 255, 180);
            DrawTextCustom(options[i], 0.06f, yPos, 0.42f, 255, 255, 255, 255);
        }
        if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 173)) menuIndex = (menuIndex + 1) % 2;
        if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 21)) {
            if (menuIndex == 0) {
                ScanOnlineMarketCars();
                menuIndex = 0;
                currentMenu = MENU_ONLINE_BUY;
            } else {
                menuIndex = 0;
                currentMenu = MENU_ONLINE_SELL;
            }
        }
    }
    else if (currentMenu == MENU_ONLINE_BUY) {
        DrawTextCustom("BUY ONLINE CARS", 0.18f, 0.08f, 0.55f, 255, 255, 255, 255, true);
        if (scannedOnlineCars.empty()) {
            DrawTextCustom("Hich sayarayak bo froshtn dananrawa!", 0.18f, 0.28f, 0.40f, 255, 150, 100, 255, true);
        } else {
            int maxItems = (int)scannedOnlineCars.size();
            for (int i = 0; i < maxItems; i++) {
                float yPos = 0.19f + (i * 0.045f);
                if (i == menuIndex) DrawRectCustom(0.18f, yPos + 0.015f, 0.26f, 0.04f, 0, 150, 255, 180);
                std::string label = scannedOnlineCars[i].displayName + " - $" + std::to_string(scannedOnlineCars[i].price);
                DrawTextCustom(label.c_str(), 0.06f, yPos, 0.38f, 255, 255, 255, 255);
            }

            OnlineListing& item = scannedOnlineCars[menuIndex];
            DrawRectCustom(0.45f, 0.28f, 0.22f, 0.35f, 20, 20, 25, 235);
            DrawTextCustom(item.displayName.c_str(), 0.45f, 0.14f, 0.50f, 0, 200, 255, 255, true);
            DrawTextCustom(("Price: $" + std::to_string(item.price)).c_str(), 0.35f, 0.20f, 0.42f, 100, 255, 100, 255);
            DrawTextCustom(("Top Speed: " + std::to_string((int)item.topSpeed) + " MPH").c_str(), 0.35f, 0.26f, 0.40f, 255, 255, 255, 255);
            DrawTextCustom(("Acceleration: " + std::to_string((int)item.accel) + "%").c_str(), 0.35f, 0.31f, 0.40f, 255, 255, 255, 255);
            DrawTextCustom(("Braking: " + std::to_string((int)item.braking) + "%").c_str(), 0.35f, 0.36f, 0.40f, 255, 255, 255, 255);

            if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 173)) menuIndex = (menuIndex + 1) % maxItems;
            if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 21)) {
                if (cash >= item.price) {
                    ModifyPlayerCash(-item.price);
                    myOwnedCars.push_back({ item.modelName, item.displayName, item.price });
                    SaveOwnedCars();
                    VEHICLE::SET_VEHICLE_NUMBER_PLATE_TEXT(item.vehHandle, "SOLD");
                    VEHICLE::SET_VEHICLE_DOORS_LOCKED(item.vehHandle, 1);
                    PED::SET_PED_INTO_VEHICLE(PLAYER::PLAYER_PED_ID(), item.vehHandle, -1);
                    currentActivePersonalVeh = item.vehHandle;
                    ShowNotification("~g~Sayarakay onlinet kri u bwa malki to!");
                    currentMenu = MENU_NONE;
                } else {
                    ShowNotification("~r~Paray tawawt nya!");
                }
            }
        }
    }
    else if (currentMenu == MENU_ONLINE_SELL) {
        DrawTextCustom("SELL YOUR CAR ONLINE", 0.18f, 0.08f, 0.55f, 255, 255, 255, 255, true);
        if (myOwnedCars.empty()) {
            DrawTextCustom("Hich sayarayakt nya bo froshtn!", 0.18f, 0.28f, 0.40f, 255, 100, 100, 255, true);
        } else {
            int maxItems = (int)myOwnedCars.size();
            for (int i = 0; i < maxItems; i++) {
                float yPos = 0.19f + (i * 0.045f);
                if (i == menuIndex) DrawRectCustom(0.18f, yPos + 0.015f, 0.26f, 0.04f, 0, 150, 255, 180);
                std::string label = myOwnedCars[i].displayName + " (Sell: $" + std::to_string(myOwnedCars[i].purchasePrice) + ")";
                DrawTextCustom(label.c_str(), 0.06f, yPos, 0.38f, 255, 255, 255, 255);
            }
            if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 173)) menuIndex = (menuIndex + 1) % maxItems;
            if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 21)) {
                OwnedCar carToSell = myOwnedCars[menuIndex];
                Vehicle v = SpawnCarAtPos(carToSell.modelName.c_str(), onlineDisplaySpot, 120.0f);
                int priceUnits = carToSell.purchasePrice / 100000;
                std::string plateCode = "SALE" + std::to_string(priceUnits);
                VEHICLE::SET_VEHICLE_NUMBER_PLATE_TEXT(v, (char*)plateCode.c_str());
                VEHICLE::SET_VEHICLE_DOORS_LOCKED(v, 2);

                myOwnedCars.erase(myOwnedCars.begin() + menuIndex);
                SaveOwnedCars();
                ModifyPlayerCash(carToSell.purchasePrice);
                ShowNotification("~g~Sayarakay danra bo froshtn la Online!");
                currentMenu = MENU_NONE;
            }
        }
    }

    if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 22)) {
        currentMenu = MENU_NONE;
    }
}

void ScriptMain() {
    LoadOwnedCars();
    SetupBlips();

    while (true) {
        Ped playerPed = PLAYER::PLAYER_PED_ID();
        Vector3 pPos = ENTITY::GET_ENTITY_COORDS(playerPed, true);

        GRAPHICS::DRAW_MARKER(1, dealershipPos.x, dealershipPos.y, dealershipPos.z - 1.0f, 0, 0, 0, 0, 0, 0, 3.0f, 3.0f, 1.0f, 0, 255, 0, 150, false, true, 2, false, nullptr, nullptr, false);
        if (SYSTEM::VDIST(pPos.x, pPos.y, pPos.z, dealershipPos.x, dealershipPos.y, dealershipPos.z) < 2.5f && currentMenu == MENU_NONE) {
            DrawHelpText("Dugmay ~INPUT_SPRINT~ (A) dabgra bo krdnaway peshangay sayara");
            if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 21)) {
                menuIndex = 0;
                currentMenu = MENU_DEALERSHIP;
            }
        }

        GRAPHICS::DRAW_MARKER(1, onlineMarketPos.x, onlineMarketPos.y, onlineMarketPos.z - 1.0f, 0, 0, 0, 0, 0, 0, 3.0f, 3.0f, 1.0f, 255, 200, 0, 150, false, true, 2, false, nullptr, nullptr, false);
        if (SYSTEM::VDIST(pPos.x, pPos.y, pPos.z, onlineMarketPos.x, onlineMarketPos.y, onlineMarketPos.z) < 2.5f && currentMenu == MENU_NONE) {
            DrawHelpText("Dugmay ~INPUT_SPRINT~ (A) dabgra bo bazari Online");
            if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 21)) {
                menuIndex = 0;
                currentMenu = MENU_ONLINE_MAIN;
            }
        }

        for (const auto& spot : parkingSpots) {
            GRAPHICS::DRAW_MARKER(1, spot.x, spot.y, spot.z - 1.0f, 0, 0, 0, 0, 0, 0, 3.5f, 3.5f, 1.0f, 0, 150, 255, 150, false, true, 2, false, nullptr, nullptr, false);
            if (SYSTEM::VDIST(pPos.x, pPos.y, pPos.z, spot.x, spot.y, spot.z) < 3.0f && currentMenu == MENU_NONE) {
                DrawHelpText("Dugmay ~INPUT_SPRINT~ (A) dabgra bo henana daraway sayarakant");
                if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 21)) {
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
        scriptUnregister(hInstance);
        break;
    }
    return TRUE;
}
