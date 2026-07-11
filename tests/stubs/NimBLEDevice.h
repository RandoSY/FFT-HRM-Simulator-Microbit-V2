#pragma once
#include <cstdint>
#include <cstddef>
#include <string>
static constexpr uint16_t BLE_HS_CONN_HANDLE_NONE = 0xFFFF;
class NimBLEServer;
class NimBLECharacteristic;
class NimBLEConnInfo { public: uint16_t getConnHandle() const { return 1; } };
class NimBLEServerCallbacks { public: virtual ~NimBLEServerCallbacks()=default; virtual void onConnect(NimBLEServer*,NimBLEConnInfo&){} virtual void onDisconnect(NimBLEServer*,NimBLEConnInfo&,int){} };
class NimBLECharacteristicCallbacks { public: virtual ~NimBLECharacteristicCallbacks()=default; virtual void onSubscribe(NimBLECharacteristic*,NimBLEConnInfo&,uint16_t){} virtual void onStatus(NimBLECharacteristic*,int){} };
namespace NIMBLE_PROPERTY { static constexpr uint32_t NOTIFY=1, READ=2; }
class NimBLECharacteristic { public: void setCallbacks(NimBLECharacteristicCallbacks*){} void setValue(const uint8_t*,size_t){} bool notify(const uint8_t*,size_t,uint16_t=BLE_HS_CONN_HANDLE_NONE) const { return true; } };
class NimBLEService { public: NimBLECharacteristic* createCharacteristic(const char*,uint32_t,uint16_t=512){static NimBLECharacteristic c;return &c;} void start(){} };
class NimBLEServer { public: void setCallbacks(NimBLEServerCallbacks*){} NimBLEService* createService(const char*){static NimBLEService s;return &s;} void updateConnParams(uint16_t,uint16_t,uint16_t,uint16_t,uint16_t){} };
class NimBLEAdvertising { public: void enableScanResponse(bool){} bool addServiceUUID(const char*){return true;} bool setAppearance(uint16_t){return true;} bool setName(const char*){return true;} void setMinInterval(uint16_t){} void setMaxInterval(uint16_t){} bool start(){return true;} bool isAdvertising() const {return true;} };
class NimBLEDevice { public: static void init(const char*){} static NimBLEServer* createServer(){static NimBLEServer s;return &s;} static NimBLEAdvertising* getAdvertising(){static NimBLEAdvertising a;return &a;} static bool startAdvertising(){return true;} };
