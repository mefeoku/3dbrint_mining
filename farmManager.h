#ifndef _FARM_MANAGER_H_
#define _FARM_MANAGER_H_

#include <Arduino.h>
#include <IPAddress.h>
#include "drivers/storage/storage.h"
#include "drivers/devices/device.h"

#define FARM_FW_VERSION "3dbrint Farm v2.5.0"
#define FARM_UDP_DISCOVERY_PORT 33345
#define FARM_UDP_CMD_PORT 33346
#define MAX_FARM_NODES 24

#if (CURRENT_BUILD_PROFILE == BUILD_PROFILE_HEADLESS) || defined(CUSTOM_ESP32_C3_NO_DISPLAY) || defined(NO_DISPLAY)
  #define FARM_VARIANT_NAME "Ekransiz"
#elif (CURRENT_BUILD_PROFILE == BUILD_PROFILE_BUTONLU) || defined(ENABLE_CAP_BUTTONS)
  #define FARM_VARIANT_NAME "Butonlu"
#else
  #define FARM_VARIANT_NAME "Ekranli"
#endif

enum FarmRole {
  FARM_ROLE_NONE = 0,
  FARM_ROLE_MASTER = 1,
  FARM_ROLE_WORKER = 2
};

const char* farmGetDeviceName();
void farmEnsureDeviceName(TSettings* cfg);
String farmGetMacString();
FarmRole farmGetRole();
int farmGetOnlineCount();
int farmGetFarmerNumber();
int farmGetCurrentMa();
double farmGetTotalMah();
bool farmIsIdentifying();

bool farmTryEspNowProvision(TSettings* cfg, String& outSsid, String& outPass, IPAddress& outMasterIp);
void farmInitAfterWifi(IPAddress knownMasterIp);
void farmLoop();

#endif // _FARM_MANAGER_H_
