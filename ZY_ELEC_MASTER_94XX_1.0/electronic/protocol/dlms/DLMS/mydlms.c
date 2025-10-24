/**
 * @file    mydlms.c
 * @author  HS.
 * @version V1.0.1
 * @date    2023-7-13
 * @brief   Main program .
 ******************************************************************************/

#include "main.h"
#include "mydlms.h"
#include "GXDLMSServer.h"
#include "server.h"
#include <string.h>

int EEPROMread(uint32_t addr)
{
  return 1;
}

int EEPROMwrite(uint32_t addr, unsigned char data)
{
  return 1;
}

uint32_t SERIALIZER_SIZE(void)
{
  return 19999; // TEST_SZ
}

int SERIALIZER_LOAD(uint32_t index, uint32_t count, void *value)
{
  if (index + count > SERIALIZER_SIZE())
  {
    return DLMS_ERROR_CODE_SERIALIZATION_LOAD_FAILURE;
  }
  unsigned char *p = (unsigned char *)value;
  uint32_t pos;
  for (pos = 0; pos != count; ++pos)
  {
    *p = EEPROMread(index + pos);
    ++p;
  }
  return 0;
}

int SERIALIZER_SAVE(uint32_t index, uint32_t count, const void *value)
{
  if (index + count > SERIALIZER_SIZE())
  {
    return DLMS_ERROR_CODE_SERIALIZATION_LOAD_FAILURE;
  }
  unsigned char *p = (unsigned char *)value;
  uint32_t pos;
  for (pos = 0; pos != count; ++pos)
  {
    EEPROMwrite(index + pos, *p);
    ++p;
  }
  return 0;
}

/////////////////////////////////////////////////////////////////////////////
// DLMS settings.
unsigned char hdlcChanged = 0;
const static char *FLAG_ID = "GRX";
uint32_t SERIAL_NUMBER = 303;

const static char * MeterSerialNumber_ID = "000000000001";


#define HDLC_HEADER_SIZE 17
#define HDLC_BUFFER_SIZE 128
#define RX_BUFFER_SIZE 256
#define PDU_BUFFER_SIZE 512
#define WRAPPER_BUFFER_SIZE 8 + PDU_BUFFER_SIZE
// Buffer where frames are saved.
unsigned char frameBuff[HDLC_BUFFER_SIZE + HDLC_HEADER_SIZE];
// Buffer where PDUs are saved.
unsigned char pduBuff[PDU_BUFFER_SIZE];
unsigned char replyFrame[HDLC_BUFFER_SIZE + HDLC_HEADER_SIZE];		//test_sz

unsigned char rx_replyFrame[RX_BUFFER_SIZE];

// Define server system title.
static unsigned char SERVER_SYSTEM_TITLE[8] = {0};

static gxByteBuffer reply;

gxByteBuffer rx_reply;

dlmsServerSettings settings;

gxValueEventArg events[10];
// Space for client password.
unsigned char PASSWORD[20];
// Space for client challenge.
unsigned char C2S_CHALLENGE[64];
// Space for server challenge.
unsigned char S2C_CHALLENGE[64];

// Define profile generic buffer row data for Load profile.
typedef struct
{
  // Date-time value of the clock.
  uint32_t time;
  // Active power L1 value.
  uint16_t activePowerL1;
} gxLoadProfileData;

// Define profile generic buffer row data for event log.
typedef struct
{
  // Date-time value of the clock.
  uint32_t time;
  // Occurred event.
  uint16_t event;
} gxEventLogData;

// Define Logical Device Name.
char LDN[17];

static gxData ldn;
// Is meter in test mode. This is used to serialize data and it's not shown in association view.
static gxData testMode;
// blockCipherKey. This is used to serialize data and it's not shown in association view.
static gxData blockCipherKey;
// authenticationKey. This is used to serialize data and it's not shown in association view.
static gxData authenticationKey;
// KEK. This is used to serialize data and it's not shown in association view.
static gxData kek;
// Server invocationCounter. This is used to serialize data and it's not shown in association view.
static gxData serverInvocationCounter;
static gxData eeprom;
static gxData eventCode;
static gxData unixTime;
static gxData invocationCounter;
// IEC HDLC Setup.
gxIecHdlcSetup hdlc;
// Don't use clock as a name. Some compilers are using clock as reserved word.
gxClock clock1;
static gxAssociationLogicalName associationNone;
static gxAssociationLogicalName associationLow;
static gxAssociationLogicalName associationHigh;
static gxAssociationLogicalName associationHighGMac;

static gxRegister activePowerL1;
static gxRegister T1positive;
static gxRegister T2positive;
static gxRegister T3positive;
static gxRegister T4positive;

static gxScriptTable scriptTableGlobalMeterReset;
static gxScriptTable scriptTableDisconnectControl;
static gxScriptTable scriptTableActivatetestMode;
static gxScriptTable scriptTableActivateNormalMode;
static gxProfileGeneric eventLog;
static gxActionSchedule actionScheduleDisconnectOpen;
static gxActionSchedule actionScheduleDisconnectClose;
static gxPushSetup pushSetup;
static gxDisconnectControl disconnectControl;
static gxProfileGeneric profileGeneric;
// static gxSapAssignment sapAssignment;
static gxSecuritySetup securitySetupLow;
static gxSecuritySetup securitySetupHigh;

static gxSerializerSettings serializerSettings;


static gxData  MeterSerialNumber;
static gxData  LogicName;
static gxData  MCP;
static gxData  TotalEnergy;
static gxData  TotalActiveEnergy;
static gxData  TotalReactiveEnergy;
static gxData  TotalPasitiveEnergy;
static gxData  TotalNagetiveEnergy;
static gxData  MeterCoverRemove;
static gxData  MeterCoverClose;

static gxRegister  Voltage;
static gxRegister  PhaseCurrent;
static gxRegister  NeutralCurrent;
static gxRegister  PowerFactor;
static gxRegister  Frequency;
static gxRegister  Power;

static gxProfileGeneric  T1_posi;
static gxProfileGeneric  T2_posi;
static gxProfileGeneric  T3_posi;
static gxProfileGeneric  B1_posi;
static gxProfileGeneric  B2_posi;
static gxProfileGeneric  B3_posi;
static gxProfileGeneric  B4_posi;
static gxProfileGeneric  B5_posi;
static gxProfileGeneric  B6_posi;


static gxActivityCalendar activityCalendarActiveTime;
gxActivityCalendar activityCalendar;
gxSpecialDaysTable specialDaysTable;
gxScriptTable tarifficationScriptTable;
gxRegisterActivation registerActivation;
gxData currentlyActiveTariff;
gxLimiter limiter;

static gxExtendedRegister  Cum_MD;

// static gxObject* NONE_OBJECTS[] = { BASE(associationNone), BASE(ldn), BASE(eeprom), BASE(sapAssignment), BASE(clock1) };

/////////////////////////////////////////////////////////////////
// Append new COSEM object to the end so serialization will work correctly.
static gxObject *ALL_OBJECTS[] = {BASE(associationNone), BASE(associationLow), BASE(associationHigh), BASE(associationHighGMac), BASE(securitySetupLow), BASE(securitySetupHigh),
                                  BASE(ldn), BASE(eeprom), BASE(testMode), BASE(eventCode),
                                  BASE(clock1),  BASE(pushSetup), BASE(scriptTableGlobalMeterReset),BASE(scriptTableDisconnectControl),BASE(activePowerL1),
																	BASE(T1positive),BASE(T2positive),BASE(T3positive),BASE(T4positive),
                                  BASE(scriptTableActivatetestMode), BASE(scriptTableActivateNormalMode), BASE(profileGeneric), BASE(eventLog),// BASE(hdlc),
                                  BASE(disconnectControl), BASE(actionScheduleDisconnectOpen), BASE(actionScheduleDisconnectClose),
                                  BASE(unixTime), BASE(invocationCounter),
                                  BASE(blockCipherKey), BASE(authenticationKey), BASE(kek), BASE(serverInvocationCounter),BASE(MeterSerialNumber),
																	BASE(Voltage),BASE(PhaseCurrent),BASE(NeutralCurrent),BASE(PowerFactor),BASE(Frequency),
																	BASE(Power),BASE(Cum_MD),BASE(activityCalendar),BASE(specialDaysTable),BASE(tarifficationScriptTable),	////BASE(activityCalendarActiveTime),
																	BASE(currentlyActiveTariff),BASE(registerActivation),BASE(limiter),};

// List of COSEM objects that are removed from association view(s).
// Objects can be used to save meter internal data.
static gxObject *INTERNAL_OBJECTS[] = {BASE(testMode), BASE(blockCipherKey), BASE(authenticationKey), BASE(kek), BASE(serverInvocationCounter)};

////////////////////////////////////////////////////
// Define what is serialized to decrease EEPROM usage.
static gxSerializerIgnore NON_SERIALIZED_OBJECTS[] = {
    // Nothing is saved when authentication is not used.
    IGNORE_ATTRIBUTE(BASE(associationNone), GET_ATTRIBUTE_ALL()),
    // Only password is saved for low and high authentication.
    IGNORE_ATTRIBUTE(BASE(associationLow), GET_ATTRIBUTE_EXCEPT(7)),
    IGNORE_ATTRIBUTE(BASE(associationHigh), GET_ATTRIBUTE_EXCEPT(7)),
    // Only scaler and unit are saved for all register objects.
    IGNORE_ATTRIBUTE_BY_TYPE(DLMS_OBJECT_TYPE_REGISTER, GET_ATTRIBUTE(2)),
    // Association object list or association atatus are never saved.
    IGNORE_ATTRIBUTE_BY_TYPE(DLMS_OBJECT_TYPE_ASSOCIATION_LOGICAL_NAME, GET_ATTRIBUTE(2, 8)),
    // Profile generic buffer is not saved.
    IGNORE_ATTRIBUTE_BY_TYPE(DLMS_OBJECT_TYPE_PROFILE_GENERIC, GET_ATTRIBUTE(2)),
    // EEPROM is not serialized.
    IGNORE_ATTRIBUTE(BASE(eeprom), GET_ATTRIBUTE_ALL())};

#ifndef USE_TIME_INTERRUPT
static uint32_t started = 0;
#endif // USE_TIME_INTERRUPT

static uint32_t executeTime = 0;

static uint16_t activePowerL1Value = 0;
		
static char MeterSerialNumberValue[12] = {0};

typedef enum
{
  // Meter is powered.
  GURUX_EVENT_CODES_POWER_UP = 0x1,
  // User has change the time.
  GURUX_EVENT_CODES_TIME_CHANGE = 0x2,
  // DST status is changed.
  GURUX_EVENT_CODES_DST = 0x4,
  // Push message is sent.
  GURUX_EVENT_CODES_PUSH = 0x8,
  // Meter makes auto connect.
  GURUX_EVENT_CODES_AUTO_CONNECT = 0x10,
  // User has change the password.
  GURUX_EVENT_CODES_PASSWORD_CHANGED = 0x20,
  // Wrong password tried 3 times.
  GURUX_EVENT_CODES_WRONG_PASSWORD = 0x40,
  // Disconnect control state is changed.
  GURUX_EVENT_CODES_OUTPUT_RELAY_STATE = 0x80,
  // User has reset the meter.
  GURUX_EVENT_CODES_GLOBAL_METER_RESET = 0x100
} GURUX_EVENT_CODES;

uint16_t eventLogRowIndex = 0;

void DLMS_sever_program(void)
{
  static unsigned char tmp[50];
  uint32_t start = time_current();
  int available;
	
	memcpy(&clock1.time.value,&MainData.mytmstruct,sizeof(MainData.mytmstruct));
	
	clock1.time.value.tm_year = (ByteBCD2HEX(MainData.mytmstruct.tm_year)+100);
	
  // Execute invokes when needed.
  if (executeTime <= start)
  {
    svr_run(&settings, start, &executeTime);
  }

  if (dlms_checkRX(&dlms_rx) != 0)
  {

//   log_print(LL_ALL, "UART2 start:%d end %d", dlms_rx.start, dlms_rx.end);

    for (available = 0; ((available < sizeof(tmp)) && (dlms_rx.end != dlms_rx.start)); available++)
    {
      tmp[available] = dlms_rx.buf[dlms_rx.start];
      dlms_rx.start++;
    }

//    uart2_sendbuf((uint8_t *)&tmp, strlen((const char *)&tmp));

    if ((available = svr_handleRequest2(&settings, tmp, available, &reply)) != 0)
    {
      GXTRACE_INT(GET_STR_FROM_EEPROM("handleRequest failed:"), available);
      bb_clear(&reply);
    }
    memset(tmp, 0, sizeof(tmp));
		
		if(reply.size)
		{
			uart2_sendbuf((uint8_t *)reply.data,reply.size);
			uart0_SendBuf((uint8_t *)reply.data,reply.size);
		}
  }
}

int dlms_checkRX(dlms_rx_t *rx)
{
  int ret;

  if (rx->end != rx->start)
  {
    ret = 1;
  }
  else
  {
    ret = 0;
  }

  return ret;
}

void mysever_init(void)
{
  ser_init(&serializerSettings);
  serializerSettings.ignoredAttributes = NON_SERIALIZED_OBJECTS;
  serializerSettings.count = sizeof(NON_SERIALIZED_OBJECTS) / sizeof(NON_SERIALIZED_OBJECTS[0]);
  bb_attach(&reply, replyFrame, 0, sizeof(replyFrame));
}

void DLMS_init(void)
{
  // Initialize serialization settings.
  ser_init(&serializerSettings);
  serializerSettings.ignoredAttributes = NON_SERIALIZED_OBJECTS;
  serializerSettings.count = sizeof(NON_SERIALIZED_OBJECTS) / sizeof(NON_SERIALIZED_OBJECTS[0]);

  // Add FLAG ID.
  memcpy(SERVER_SYSTEM_TITLE, FLAG_ID, 3);
  // ADD serial number.
  memcpy(SERVER_SYSTEM_TITLE + 4, &SERIAL_NUMBER, 4);
  // #ifndef ARDUINO_ARCH_ESP32
  //   // initialize digital pin LED_BUILTIN as an output.
  //   pinMode(LED_BUILTIN, OUTPUT);
  // #endif //ARDUINO_ARCH_ESP32
  bb_attach(&reply, replyFrame, 0, sizeof(replyFrame));
  bb_attach(&rx_reply, rx_replyFrame, 0, sizeof(rx_replyFrame));

  Server_init(1, DLMS_INTERFACE_TYPE_HDLC, HDLC_BUFFER_SIZE, PDU_BUFFER_SIZE, frameBuff, sizeof(frameBuff), pduBuff, sizeof(pduBuff));
  settings.pushClientAddress = 64;
  // Serial 1 is used to send trace.
  //  Serial1.begin(9600);  
  createObjects(); 
  // Set default clock.
  //  Server.setDefaultClock(&clock1);

  settings.defaultClock = &clock1;

  char testmode = GX_GET_BOOL(testMode.value);
  GX_BOOL(testMode.value) = 1;
  // Communication speed is trace always because this is causing most of the problems.
  GXTRACE_INT(GET_STR_FROM_EEPROM("Communication speed"), getCommunicationSpeed());
  if (testmode)
  {
    GXTRACE(GET_STR_FROM_EEPROM("Test mode Is ON."), NULL);
  }
  else
  {
    GXTRACE(GET_STR_FROM_EEPROM("Test mode Is OFF."), NULL);
  }
  GXTRACE(GET_STR_FROM_EEPROM("LLS password: "), (char *)associationLow.secret.data);
  GXTRACE(GET_STR_FROM_EEPROM("HLS password: "), (char *)associationHigh.secret.data);
  GX_BOOL(testMode.value) = testmode;
  //  // start serial port with wanted communication speed:
  //  Serial.begin(getCommunicationSpeed());
  //  while (!Serial) {																												//�򿪴���
  //    //  ; // wait for serial port to connect. Needed for native USB port only
  //  }
  updateState(GURUX_EVENT_CODES_POWER_UP);

  //  GXTRACE_INT(GET_STR_FROM_EEPROM("EEPROM size"), EEPROM.length());//��ӡ��־�鿴EEPROM�ڴ��С

#ifdef ARDUINO_ARCH_ESP8266
  // Start Wifi.
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  while (WiFi.waitForConnectResult() != WL_CONNECTED)
  {
    GXTRACE(GET_STR_FROM_EEPROM("Connection Failed! Rebooting..."), NULL);
    delay(2000);
  }
  tcpServer.begin();
  Serial.print(WiFi.localIP().toString().c_str());
  GXTRACE(PSTR("Server started with IP address."), WiFi.localIP().toString().c_str());
#endif // ARDUINO_ARCH_ESP8266

#ifdef USE_TIME_INTERRUPT
  setTimer();
#endif // USE_TIME_INTERRUPT
  executeTime = 0;
  GXTRACE(GET_STR_FROM_EEPROM("Server started."), NULL);
}

int Server_init(
    uint8_t useLogicalNameReferencing,
    DLMS_INTERFACE_TYPE interfaceType,
    // Max frame size.
    unsigned short frameSize,
    // Max PDU size.
    unsigned short pduSize,
    // Buffer where received frames are saved.
    unsigned char *frameBuffer,
    // Size of frame buffer.
    unsigned short frameBufferSize,
    // PDU Buffer.
    unsigned char *pduBuffer,
    // Size of PDU buffer.
    unsigned short pduBufferSize)
{
  // Initialize DLMS settings.
  svr_init(&settings, useLogicalNameReferencing, interfaceType, frameSize, pduSize, frameBuffer, frameBufferSize, pduBuffer, pduBufferSize);
#ifdef DLMS_IGNORE_MALLOC
  // Allocate space for read list.
  vec_attach(&settings.transaction.targets, events, 0, sizeof(events) / sizeof(events[0]));
#endif // DLMS_IGNORE_MALLOC
  // Allocate space for client password.
  BB_ATTACH(settings.base.password, PASSWORD, 0);
  // Allocate space for client challenge.
  BB_ATTACH(settings.base.ctoSChallenge, C2S_CHALLENGE, 0);
  // Allocate space for server challenge.
  BB_ATTACH(settings.base.stoCChallenge, S2C_CHALLENGE, 0);
  // Set master key (KEK) to 1111111111111111.
  unsigned char KEK[16] = {0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31};
// unsigned char KEK[16] = {0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33};//test_sz

	#ifdef DLMS_IGNORE_MALLOC
  memcpy(settings.base.kek, KEK, sizeof(KEK));
  settings.base.serializedPdu = &settings.info.data;
#else
  bb_set(&settings.base.kek, KEK, sizeof(KEK));
#endif // DLMS_IGNORE_MALLOC
  return 0;
}

/////////////////////////////////////////////////////////////////////////////
// Client has made connection to the server.
/////////////////////////////////////////////////////////////////////////////
int svr_connected(
    dlmsServerSettings *settings)
{
  if (settings->base.connected == DLMS_CONNECTION_STATE_HDLC)
  {
    GXTRACE(("svr_connected to HDLC level."), NULL); // ��־
  }
  else if ((settings->base.connected & DLMS_CONNECTION_STATE_DLMS) != 0)
  {
    GXTRACE(("svr_connected DLMS level."), NULL); // ��־
  }
  return 0;
}

unsigned char svr_isTarget(
    dlmsSettings *settings,
    uint32_t serverAddress,
    uint32_t clientAddress)
{
  GXTRACE(GET_STR_FROM_EEPROM("svr_isTarget."), NULL); // ��־
  objectArray objects;
  oa_init(&objects);
  unsigned char ret = 0;
  uint16_t pos;
  gxObject *tmp[6];
  oa_attach(&objects, tmp, sizeof(tmp) / sizeof(tmp[0]));
  objects.size = 0;
  if (oa_getObjects(&settings->objects, DLMS_OBJECT_TYPE_ASSOCIATION_LOGICAL_NAME, &objects) == 0)
  {
    gxAssociationLogicalName *a;
    for (pos = 0; pos != objects.size; ++pos)
    {
      if (oa_getByIndex(&objects, pos, (gxObject **)&a) == 0)
      {
        if (a->clientSAP == clientAddress)
        {
          ret = 1;
          switch (a->authenticationMechanismName.mechanismId)
          {
          case DLMS_AUTHENTICATION_NONE:
            // Client connects without authentication.
            GXTRACE(GET_STR_FROM_EEPROM("Connecting without authentication."), NULL); // ��־
            break;
          case DLMS_AUTHENTICATION_LOW:
            // Client connects using low authentication.
            GXTRACE(GET_STR_FROM_EEPROM("Connecting using Low authentication."), NULL); // ��־
            break;
          default:
            // Client connects using High authentication.
            GXTRACE(GET_STR_FROM_EEPROM("Connecting using High authentication."), NULL); // ��־
            break;
          }
          break;
        }
      }
    }
  }
  if (ret == 0)
  {
    GXTRACE_INT(GET_STR_FROM_EEPROM("Invalid authentication level."), clientAddress); // ��־
    // Authentication is now allowed. Meter is quiet and doesn't return an error.
  }
  else
  {
    // If address is not broadcast or serial number.
    if (!(serverAddress == 1 || serverAddress == 0x3FFF || serverAddress == 0x7F ||
          (serverAddress & 0x3FFF) == SERIAL_NUMBER % 10000 + 1000)) 
    {
      ret = 0;
    }
    if (ret == 0)
    {
      GXTRACE_INT(GET_STR_FROM_EEPROM("Invalid server address"), serverAddress); // ��־
    }
  }
  return ret;
}

/**
  Get attribute access level.
*/
DLMS_ACCESS_MODE svr_getAttributeAccess(
    dlmsSettings *settings,
    gxObject *obj,
    unsigned char index)
{
  // GXTRACE("svr_getAttributeAccess", NULL);
  //  Only read is allowed if authentication is not used.
  if (index == 1 || settings->authentication == DLMS_AUTHENTICATION_NONE)
  {
    return DLMS_ACCESS_MODE_READ;
  }
  if (obj->objectType == DLMS_OBJECT_TYPE_ASSOCIATION_LOGICAL_NAME)
  {
    return getAssociationAttributeAccess(settings, index);
  }
  if (obj->objectType == DLMS_OBJECT_TYPE_PROFILE_GENERIC)
  {
    return getProfileGenericAttributeAccess(settings, obj, index);
  }
  if (obj->objectType == DLMS_OBJECT_TYPE_PUSH_SETUP)
  {
    return getPushSetupAttributeAccess(settings, index);
  }
  if (obj->objectType == DLMS_OBJECT_TYPE_DISCONNECT_CONTROL)
  {
    return getDisconnectControlAttributeAccess(settings, index);
  }
  if (obj->objectType == DLMS_OBJECT_TYPE_DISCONNECT_CONTROL)
  {
    return getDisconnectControlAttributeAccess(settings, index);
  }
  if (obj->objectType == DLMS_OBJECT_TYPE_ACTION_SCHEDULE)
  {
    return getActionSchduleAttributeAccess(settings, index);
  }
  if (obj->objectType == DLMS_OBJECT_TYPE_SCRIPT_TABLE)
  {
    return getScriptTableAttributeAccess(settings, index);
  }
  if (obj->objectType == DLMS_OBJECT_TYPE_REGISTER)
  {
    return getRegisterAttributeAccess(settings, index);
  }
  if (obj->objectType == DLMS_OBJECT_TYPE_DATA)
  {
    return getDataAttributeAccess(settings, index);
  }
  if (obj->objectType == DLMS_OBJECT_TYPE_IEC_HDLC_SETUP)
  {
    return getHdlcSetupAttributeAccess(settings, index);
  }

  // Only read is allowed for Low authentication.
  if (settings->authentication == DLMS_AUTHENTICATION_LOW)
  {
    return DLMS_ACCESS_MODE_READ;
  }
  // All writes are allowed for High authentication.
  return DLMS_ACCESS_MODE_READ_WRITE;
}

// Get attribute access level for profile generic.
DLMS_ACCESS_MODE getProfileGenericAttributeAccess(
    dlmsSettings *settings,
    gxObject *obj,
    unsigned char index)
{
  // Only read is allowed for event log.
  if (obj == BASE(eventLog))
  {
    return DLMS_ACCESS_MODE_READ;
  }
  // Write is allowed only for High authentication.
  if (settings->authentication > DLMS_AUTHENTICATION_LOW)
  {
    switch (index)
    {
    case 4: // capturePeriod
      return DLMS_ACCESS_MODE_READ_WRITE;
    default:
      break;
    }
  }
  return DLMS_ACCESS_MODE_READ;
}

// Get attribute access level for Push Setup.
DLMS_ACCESS_MODE getPushSetupAttributeAccess(
    dlmsSettings *settings,
    unsigned char index)
{
  // Write is allowed only for High authentication.
  if (settings->authentication > DLMS_AUTHENTICATION_LOW)
  {
    switch (index)
    {
    case 2: // pushObjectList
    case 4: // communicationWindow
      return DLMS_ACCESS_MODE_READ_WRITE;
    default:
      break;
    }
  }
  return DLMS_ACCESS_MODE_READ;
}

// Get attribute access level for Disconnect Control.
DLMS_ACCESS_MODE getDisconnectControlAttributeAccess(
    dlmsSettings *settings,
    unsigned char index)
{
  return DLMS_ACCESS_MODE_READ;
}

// Get attribute access level for register schedule.
DLMS_ACCESS_MODE getActionSchduleAttributeAccess(
    dlmsSettings *settings,
    unsigned char index)
{
  // Write is allowed only for High authentication.
  if (settings->authentication > DLMS_AUTHENTICATION_LOW)
  {
    switch (index)
    {
    case 4: // Execution time.
      return DLMS_ACCESS_MODE_READ_WRITE;
    default:
      break;
    }
  }
  return DLMS_ACCESS_MODE_READ;
}

// Get attribute access level for register.
DLMS_ACCESS_MODE getRegisterAttributeAccess(
    dlmsSettings *settings,
    unsigned char index)
{
  return DLMS_ACCESS_MODE_READ;
}

// Get attribute access level for data objects.
DLMS_ACCESS_MODE getDataAttributeAccess(
    dlmsSettings *settings,
    unsigned char index)
{
  return DLMS_ACCESS_MODE_READ;
}

// Get attribute access level for script table.
DLMS_ACCESS_MODE getScriptTableAttributeAccess(
    dlmsSettings *settings,
    unsigned char index)
{
  return DLMS_ACCESS_MODE_READ;
}

// Get attribute access level for IEC HDLS setup.
DLMS_ACCESS_MODE getHdlcSetupAttributeAccess(
    dlmsSettings *settings,
    unsigned char index)

{
  // Write is allowed only for High authentication.
  if (settings->authentication > DLMS_AUTHENTICATION_LOW)
  {
    switch (index)
    {
    case 2: // Communication speed.
    case 7:
    case 8:
      return DLMS_ACCESS_MODE_READ_WRITE;
    default:
      break;
    }
  }
  return DLMS_ACCESS_MODE_READ;
}

// Get attribute access level for association LN.
DLMS_ACCESS_MODE getAssociationAttributeAccess(
    dlmsSettings *settings,
    unsigned char index)
{
  // If secret
  if (settings->authentication == DLMS_AUTHENTICATION_LOW && index == 7)
  {
    return DLMS_ACCESS_MODE_READ_WRITE;
  }
  return DLMS_ACCESS_MODE_READ;
}

/**
  Get method access level.
*/
DLMS_METHOD_ACCESS_MODE svr_getMethodAccess(
    dlmsSettings *settings,
    gxObject *obj,
    unsigned char index)
{
  // Methods are not allowed.
  if (settings->authentication == DLMS_AUTHENTICATION_NONE)
  {
    return DLMS_METHOD_ACCESS_MODE_NONE;
  }
  // Only clock methods are allowed.
  if (settings->authentication == DLMS_AUTHENTICATION_LOW)
  {
    if (obj->objectType == DLMS_OBJECT_TYPE_CLOCK)
    {
      return DLMS_METHOD_ACCESS_MODE_ACCESS;
    }
    return DLMS_METHOD_ACCESS_MODE_NONE;
  }
  return DLMS_METHOD_ACCESS_MODE_ACCESS;
}

/////////////////////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////////////////
void svr_postAction(
    dlmsSettings *settings,
    gxValueEventCollection *args)
{
  gxValueEventArg *e;
  int ret, pos;
  uint32_t action;
  for (pos = 0; pos != args->size; ++pos)
  {
    if ((ret = vec_getByIndex(args, pos, &e)) != 0)
    {
      return;
    }
    GXTRACE_LN(GET_STR_FROM_EEPROM("svr_postAction: "), e->target->objectType, e->target->logicalName);
    if ((action = svr_isChangedWithAction((DLMS_OBJECT_TYPE)e->target->objectType, e->index)) != 0)
    {
      // Save settings to EEPROM.
      if (e->error == 0)
      {
        saveSettings(e->target, action);
      }
      else
      {
        // Load default settings if there is an error.
        loadSettings();
      }
    }
  }
}

void svr_postGet(
    dlmsSettings *settings,
    gxValueEventCollection *args)
{
}

/////////////////////////////////////////////////////////////////////////////
// Save data to the EEPROM.
//
// Only updated value is saved. This is done because write to EEPROM is slow
// and there is a limit how many times value can be written to the EEPROM.
/////////////////////////////////////////////////////////////////////////////
int saveSettings(gxObject *savedObject, uint16_t savedAttributes)
{
  int ret = 0;
  serializerSettings.savedObject = savedObject;
  serializerSettings.savedAttributes = savedAttributes;
  if ((ret = ser_saveObjects(&serializerSettings, ALL_OBJECTS, sizeof(ALL_OBJECTS) / sizeof(ALL_OBJECTS[0]))) != 0)
  {
    GXTRACE_INT(GET_STR_FROM_EEPROM("saveObjects failed: "), ret);
  }
  else
  {
    GXTRACE_INT(GET_STR_FROM_EEPROM("saveObjects succeeded. Index: "), serializerSettings.updateStart);
    GXTRACE_INT(GET_STR_FROM_EEPROM("Count: "), serializerSettings.updateEnd - serializerSettings.updateStart);
  }
  return ret;
}

/////////////////////////////////////////////////////////////////////////////
// Load data from the EEPROM.
// Returns serialization version or zero if data is not saved.
/////////////////////////////////////////////////////////////////////////////
int loadSettings(void)
{
  int ret = 0;
  serializerSettings.position = 0;
  ret = ser_loadObjects(&settings.base, &serializerSettings, ALL_OBJECTS, sizeof(ALL_OBJECTS) / sizeof(ALL_OBJECTS[0]));
  if (ret != 0)
  {
    GXTRACE_INT(GET_STR_FROM_EEPROM("Failed to load settings from EEPROM."), serializerSettings.position);
  }
  return ret;
}

/////////////////////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////////////////
void svr_preAction(
    dlmsSettings *settings,
    gxValueEventCollection *args)
{
  gxValueEventArg *e;
  int ret, pos;
  for (pos = 0; pos != args->size; ++pos)
  {
    if ((ret = vec_getByIndex(args, pos, &e)) != 0)
    {
      return;
    }
    GXTRACE_LN(GET_STR_FROM_EEPROM("svr_preAction: "), e->target->objectType, e->target->logicalName);
    if (e->target == BASE(profileGeneric))
    {
      handleLoadProfileActions(e);
      e->handled = 1;
    } 
    else if (e->target == BASE(eventLog))
    {
      handleEventLogActions(e);
      e->handled = 1;
    }
    else if (e->target == BASE(activePowerL1))
    {
      // Set default value for active power.
      activePowerL1Value = 0;
      e->handled = 1;
    }
    else if (e->target == BASE(pushSetup) && e->index == 1)
    {
      updateState(GURUX_EVENT_CODES_PUSH);
      sendPush(settings, (gxPushSetup *)e->target);
      e->handled = 1;
    }
    // If client wants to clear EEPROM data using Global meter reset script.
    else if (e->target == BASE(scriptTableGlobalMeterReset) && e->index == 1)
    {
      // Initialize serialization version number so default values are used on next connection.
      EEPROMwrite(0, 0);
      // Load objects again.
      //      createObjects();				
      // Uncomment this if you want to clear all data from the EEPROM.
      // It's taking a long time.
      /*
        for (int i = 0; i < EEPROM.length(); i++)
        {
					EEPROM.write(i, 0xFF);			//test_Sz   ����ֵ����Ҫ��Ŀǰûʱ����   23-08-16
        }
      */ 
      updateState(GURUX_EVENT_CODES_GLOBAL_METER_RESET);
      e->handled = 1;
    }
    else if (e->target == BASE(disconnectControl))
    {
      updateState(GURUX_EVENT_CODES_OUTPUT_RELAY_STATE);
      // Disconnect. Turn led OFF.
      if (e->index == 1)
      {
        // If there is not buildin LED.
        // #ifndef ARDUINO_ARCH_ESP32
        //         digitalWrite(LED_BUILTIN, LOW);
        // #endif //ARDUINO_ARCH_ESP32
      }
      else // Reconnnect. Turn LED ON.
      {
        // If there is not buildin LED.
        // #ifndef ARDUINO_ARCH_ESP32
        //         digitalWrite(LED_BUILTIN, HIGH);
        // #endif //ARDUINO_ARCH_ESP32
      }
    }
    else if (e->target == BASE(scriptTableActivatetestMode))
    {
      // Activate test mode.
      GX_BOOL(testMode.value) = 1;
      saveSettings(BASE(testMode), GET_ATTRIBUTE(2));
    }
    else if (e->target == BASE(scriptTableActivateNormalMode))
    {
      // Activate normal mode.
      GX_BOOL(testMode.value) = 0;
      saveSettings(BASE(testMode), GET_ATTRIBUTE(2));
    }
  }
}

// Create objects and load values from EEPROM.
void createObjects(void)
{
  int ret;
  if ((ret = addLogicalDeviceName()) != 0 ||
      (ret = addEeprom()) != 0 ||
      (ret = addTestMode()) != 0 ||
      (ret = addBlockCipherKey()) != 0 ||
      (ret = addAuthenticationKey()) != 0 ||
      (ret = addKek()) != 0 ||
      (ret = addServerInvocationCounter()) != 0 ||
      (ret = addEventCode()) != 0 ||
      (ret = addUnixTime()) != 0 ||
      (ret = addInvocationCounter()) != 0 ||
      (ret = addClockObject()) != 0 ||
      (ret = addRegisterObject()) != 0 ||
      (ret = addAssociationNone()) != 0 ||
      (ret = addAssociationLow()) != 0 ||
      (ret = addAssociationHigh()) != 0 ||
      (ret = addAssociationHighGMac()) != 0 ||
      (ret = addSecuritySetupLow()) != 0 || // ����ֵ����Ҫ��Ŀǰûʱ����
      (ret = addSecuritySetupHigh()) != 0 ||
      (ret = addPushSetup()) != 0 ||
      (ret = addscriptTableGlobalMeterReset()) != 0 ||
      (ret = addscriptTableDisconnectControl()) != 0 ||
      (ret = addscriptTableActivatetestMode()) != 0 ||
      (ret = addscriptTableActivateNormalMode()) != 0 ||
      (ret = addLoadProfileProfileGeneric()) != 0 ||
      (ret = addEventLogProfileGeneric()) != 0 ||
      (ret = addActionScheduleDisconnectOpen()) != 0 ||
      (ret = addActionScheduleDisconnectClose()) != 0 ||
      (ret = addDisconnectControl()) != 0 ||
      (ret = addIecHdlcSetup()) != 0 ||
			
			(ret = addMeterSerialNumber()) != 0 ||
			(ret = addVoltage()) != 0 ||
			(ret = addPhaseCurrent()) != 0 ||
			(ret = addNeutralCurrent()) != 0 ||
			(ret = addPowerFactor()) != 0 ||
			(ret = addFrequency()) != 0 ||
			(ret = addPower()) != 0 ||
//			(ret = addactivityCalendarActiveTime()) != 0 ||

			(ret = addT1positiveObject()) != 0 ||
			(ret = addT2positiveObject()) != 0 ||
			(ret = addT3positiveObject()) != 0 ||
			(ret = addT4positiveObject()) != 0 ||			
			(ret = addRegisterActivation()) != 0 ||			
			(ret = addTarifficationScriptTable()) != 0 ||
			(ret = addActivityCalendar()) != 0 ||
			(ret = addSpecialDaysTable()) != 0 ||
			(ret = addCurrentlyActiveTariff()) != 0 ||
			(ret = addLimiter()) != 0 ||
			
			(ret = addCum_MD()) != 0 ||
			
      (ret = Server_initObjects(ALL_OBJECTS, sizeof(ALL_OBJECTS) / sizeof(ALL_OBJECTS[0]))) != 0 ||
      (ret = Server_internalObjects(INTERNAL_OBJECTS, sizeof(INTERNAL_OBJECTS) / sizeof(INTERNAL_OBJECTS[0]))) != 0 ||
      // Start server
      (ret = Server_initialize()) != 0)
						
			{
					GXTRACE_INT(GET_STR_FROM_EEPROM("Failed to start the meter!"), ret);
					executeTime = 0;
					return;
			}
			if ((ret = loadSettings()) != 0)
			{
					GXTRACE_INT(GET_STR_FROM_EEPROM("Failed to load settings from EEPROM."), ret);
					executeTime = 0;
			}
			GXTRACE(GET_STR_FROM_EEPROM("Meter started."), NULL);
}

int sendPush(
    dlmsSettings *settings,
    gxPushSetup *push)
{
  GXTRACE_LN(GET_STR_FROM_EEPROM("sendPush"), push->base.objectType, push->base.logicalName);
  int ret, pos;
  message messages;
  if (push->pushObjectList.size == 0)
  {
    GXTRACE(GET_STR_FROM_EEPROM("sendPush Failed. No objects selected."), NULL);
    return DLMS_ERROR_CODE_INVALID_PARAMETER;
  }
  unsigned char pduBuff[PDU_BUFFER_SIZE];
  gxByteBuffer pdu;
  bb_attach(&pdu, pduBuff, 0, sizeof(pduBuff));
  settings->serializedPdu = &pdu;
  unsigned char data[PDU_BUFFER_SIZE];
  gxByteBuffer bb;
  bb_attach(&bb, data, 0, sizeof(data));

#ifdef DLMS_IGNORE_MALLOC
  gxByteBuffer *tmp[] = {&bb};
  ;
  mes_attach(&messages, tmp, 1);
#else
  mes_init(&messages);
#endif // DLMS_IGNORE_MALLOC

  if ((ret = generatePushSetupMessages(push, &messages)) == 0)
  {
    for (pos = 0; pos != messages.size; ++pos)
    {
      //      Serial.write(bb.data, bb.size);		//test_sz  ���ڷ���
      //      Serial.flush();										//USB���� ����Ҫ
    }
  }
  if (ret != 0)
  {
    GXTRACE(GET_STR_FROM_EEPROM("generatePushSetupMessages Failed."), NULL);
  }
  mes_clear(&messages);
  return ret;
}

int generatePushSetupMessages(gxPushSetup *push, message *messages)
{
  return notify_generatePushSetupMessages(&settings.base, 0, push, messages);
}

void updateState(uint16_t value)
{
  GX_UINT16(eventCode.value) = value;
  captureEventLog(value);
  // Update Entries in use for even log.
  saveSettings(BASE(eventLog), GET_ATTRIBUTE(7));
}

//===

uint16_t loadProfileRowIndex = 0;

void handleLoadProfileActions(
    gxValueEventArg *it)
{
  if (it->index == 1)
  {
    // Profile generic clear is called. Clear data.
    profileGeneric.entriesInUse = 0;
    loadProfileRowIndex = 0;
  }
  else if (it->index == 2)
  {
    gxLoadProfileData row;
    // Profile generic Capture is called. Save data to the buffer.
    // We are using ring buffer here.
    row.time = time_current();
    row.activePowerL1 = readActivePowerValue();
    SERIALIZER_SAVE(SETTINGS_BUFFER_SIZE + loadProfileRowIndex * sizeof(gxLoadProfileData), sizeof(gxLoadProfileData), &row);
    // Update how many entries is used until buffer is full.
    if (profileGeneric.entriesInUse != profileGeneric.profileEntries)
    {
      ++profileGeneric.entriesInUse;
    }
    loadProfileRowIndex = loadProfileRowIndex % profileGeneric.profileEntries;
    saveSettings(BASE(profileGeneric), GET_ATTRIBUTE(7));
  }
}

void handleEventLogActions(
    gxValueEventArg *it)
{
  if (it->index == 1)
  {
    // Profile generic clear is called. Clear data.
    eventLog.entriesInUse = 0;
    eventLogRowIndex = 0;
  }
  else if (it->index == 2)
  {
    captureEventLog(readEventCode());
  }
}

void captureEventLog(uint16_t value)
{
  gxEventLogData row;
  // Profile generic Capture is called. Save data to the buffer.
  // Ring buffer is used here.
  row.time = time_current();
  row.event = value;
  SERIALIZER_SAVE(SETTINGS_BUFFER_SIZE + LOAD_PROFILE_BUFFER_SIZE + eventLogRowIndex * sizeof(gxEventLogData), sizeof(gxEventLogData), &row);
  // Update how many entries is used until buffer is full.
  if (eventLog.entriesInUse != eventLog.profileEntries)
  {
    ++eventLog.entriesInUse;
  }
  // Update row index where next row is added.
  ++eventLogRowIndex;
  eventLogRowIndex = eventLogRowIndex % eventLog.profileEntries;
  saveSettings(BASE(eventLog), GET_ATTRIBUTE(7));
}

///////////////////////////////////////////////////////////////////////
// Returns the number of milliseconds passed since the Arduino board began running the current program.
// This number will overflow (go back to zero), after approximately 50 days.
///////////////////////////////////////////////////////////////////////
uint32_t time_elapsed(void)
{
  uint32_t time;
	
	time = 1;
	
  return time; // test_sz   ����ʱ�� ��Ҫ����
}

void svr_preGet(
    dlmsSettings *settings,
    gxValueEventCollection *args)
{
  gxValueEventArg *e;
  int ret, pos;
  for (pos = 0; pos != args->size; ++pos)
  {
    if ((ret = vec_getByIndex(args, pos, &e)) != 0)
    {
      return;
    }
  }
}

///////////////////////////////////////////////////////////////////////
// Get current time.
// Note! Real clock is missing from the Arduino.
// Because there is no clock, clock object keeps base time and uptime is added to that.
///////////////////////////////////////////////////////////////////////
uint32_t time_current(void)
{
#ifdef USE_TIME_INTERRUPT
  return time_toUnixTime2(&clock1.time);
#else
  uint32_t tmp = time_elapsed() - started;
  tmp /= 1000;
  tmp += time_toUnixTime2(&clock1.time);
  return tmp;
#endif // USE_TIME_INTERRUPT
}

uint16_t readEventCode(void)
{
  return eventCode.value.uiVal;
}

uint16_t readActivePowerValue(void)
{
  return activePowerL1Value;
}

/////////////////////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////////////////
void svr_postRead(
    dlmsSettings *settings,
    gxValueEventCollection *args)
{
  gxValueEventArg *e;
  int ret, pos;
  for (pos = 0; pos != args->size; ++pos)
  {
    if ((ret = vec_getByIndex(args, pos, &e)) != 0)
    {
      return;
    }
    GXTRACE_LN(GET_STR_FROM_EEPROM("svr_postRead: "), e->target->objectType, e->target->logicalName);
  }
}

/////////////////////////////////////////////////////////////////////////////
// Only updated value is saved. This is done because write to EEPROM is slow
// and there is a limit how many times value can be written to the EEPROM.
/////////////////////////////////////////////////////////////////////////////
void svr_postWrite(
    dlmsSettings *settings,
    gxValueEventCollection *args)
{
  gxValueEventArg *e;
  int ret, pos;
  for (pos = 0; pos != args->size; ++pos)
  {
    if ((ret = vec_getByIndex(args, pos, &e)) != 0)
    {
      return;
    }
    GXTRACE_LN(GET_STR_FROM_EEPROM("svr_postWrite: "), e->target->objectType, e->target->logicalName);
    if (e->error == 0)
    {
      // Save settings to EEPROM.
      saveSettings(e->target, GET_ATTRIBUTE(e->index));
      // This is only for serialization testing. It can be remove later.
      loadSettings();
    }
    else
    {
      // Reject changes loading previous settings if there is an error.
      loadSettings();
    }
  }
  // Reset execute time to update execute time if user add new execute times or changes the time.
  executeTime = 0;
}

/////////////////////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////////////////
void svr_preWrite(
    dlmsSettings *settings,
    gxValueEventCollection *args)
{
  gxValueEventArg *e;
  int ret, pos;
  for (pos = 0; pos != args->size; ++pos)
  {
    if ((ret = vec_getByIndex(args, pos, &e)) != 0)
    {
      return;
    }
    // Set new base time if user wants to set date and time.
    if (e->target == BASE(clock1) && e->index == 2)
    {
      updateState(GURUX_EVENT_CODES_TIME_CHANGE);
#ifndef USE_TIME_INTERRUPT
      started = time_elapsed();
#endif // USE_TIME_INTERRUPT
    }
    GXTRACE_LN(GET_STR_FROM_EEPROM("svr_preWrite: "), e->target->objectType, e->target->logicalName);
  }
}

/////////////////////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////////////////
void svr_preRead(
    dlmsSettings *settings,
    gxValueEventCollection *args)
{
  gxValueEventArg *e;
  int ret, pos;
  DLMS_OBJECT_TYPE type;
  for (pos = 0; pos != args->size; ++pos)
  {
    if ((ret = vec_getByIndex(args, pos, &e)) != 0)
    {
      return;
    }
    GXTRACE_LN(GET_STR_FROM_EEPROM("svr_preRead: "), e->target->objectType, e->target->logicalName);
    // Let framework handle Logical Name read.
    if (e->index == 1)
    {
      continue;
    }
    if (e->target == BASE(eeprom))
    {
      // If EEPROM is read.
      gxSerializerSettings serializerSettings;
      ser_init(&serializerSettings);
      if (e->transactionEndIndex == 0)
      {
        uint32_t size;
        if ((ret = ser_getDataSize(&serializerSettings, &size)) != 0)
        {
          GXTRACE_INT(GET_STR_FROM_EEPROM("ser_getDataSize failed: "), ret);
          e->error = DLMS_ERROR_CODE_INVALID_PARAMETER;
          break;
        }
        // Add version and data size to the data.
        size += 5;
        e->transactionStartIndex = 0;
        e->transactionEndIndex = size;
        bb_clear(e->value.byteArr);
        bb_setUInt8(e->value.byteArr, DLMS_DATA_TYPE_OCTET_STRING);
        hlp_setObjectCount(size, e->value.byteArr);
      }
      uint16_t count = (e->transactionEndIndex - e->transactionStartIndex);
      if (count > 100)
      {
        count = 100;
      }
      unsigned char ch;
      while (count != 0)
      {
        SERIALIZER_LOAD(e->transactionStartIndex, 1, &ch);
        bb_setUInt8(e->value.byteArr, ch);
        ++e->transactionStartIndex;
        --count;
      }
      e->handled = 1;
    }
		 
    // Get target type.
    type = (DLMS_OBJECT_TYPE)e->target->objectType;
    // Let Framework will handle Association objects and profile generic automatically.
    if (type == DLMS_OBJECT_TYPE_ASSOCIATION_LOGICAL_NAME ||
        type == DLMS_OBJECT_TYPE_ASSOCIATION_SHORT_NAME)
    {
      continue;
    }
    // Update value by one every time when user reads register.
    if (e->target == &activePowerL1.base && e->index == 2)
    {
      readActivePowerValue();
    }
    // Get time if user want to read date and time.
    if (e->target == BASE(clock1) && e->index == 2)
    {
#ifndef USE_TIME_INTERRUPT
      gxtime dt;
      time_now(&dt, 1);
      e->error = (DLMS_ERROR_CODE)cosem_setDateTimeAsOctetString(e->value.byteArr, &dt);
      e->value.vt = DLMS_DATA_TYPE_DATETIME;
      e->handled = 1;
#endif // USE_TIME_INTERRUPT
    }
    else if (e->target == BASE(profileGeneric) && e->index == 2)
    {
      e->error = (DLMS_ERROR_CODE)readProfileGeneric(settings, &profileGeneric, 0, e);
    }
    else if (e->target == BASE(eventLog) && e->index == 2)
    {
      e->error = (DLMS_ERROR_CODE)readProfileGeneric(settings, &eventLog, 1, e);
    }
  }
}

int readProfileGeneric(
    dlmsSettings *settings,
    gxProfileGeneric *pg,
    unsigned char type,
    gxValueEventArg *e)
{
  unsigned char first = e->transactionEndIndex == 0;
  int ret = 0;
  gxArray captureObjects;
  gxTarget CAPTURE_OBJECT[10] = {0};
  ARR_ATTACH(captureObjects, CAPTURE_OBJECT, 0);

  e->byteArray = 1;
  e->handled = 1;
  // If reading first time.
  if (first)
  {
    // Read all.
    if (e->selector == 0)
    {
      e->transactionStartIndex = 1;
      e->transactionEndIndex = pg->entriesInUse;
    }
    else if (e->selector == 1)
    {
      // Read by entry. Find start and end index from the ring buffer.
      if ((ret = getProfileGenericDataByRangeFromRingBuffer(settings, type, e)) != 0 ||
          (ret = cosem_getColumns(&pg->captureObjects, e->selector, &e->parameters, &captureObjects)) != 0)
      {
        e->transactionStartIndex = e->transactionEndIndex = 0;
      }
    }
    else if (e->selector == 2)
    {
      if ((ret = cosem_checkStructure(e->parameters.byteArr, 4)) != 0 ||
          (ret = cosem_getUInt32(e->parameters.byteArr, &e->transactionStartIndex)) != 0 ||
          (ret = cosem_getUInt32(e->parameters.byteArr, &e->transactionEndIndex)) != 0 ||
          (ret = cosem_getColumns(&pg->captureObjects, e->selector, &e->parameters, &captureObjects)) != 0)
      {
        e->transactionStartIndex = e->transactionEndIndex = 0;
      }
      else
      {
        // If start index is too high.
        if (e->transactionStartIndex > pg->entriesInUse)
        {
          e->transactionStartIndex = e->transactionEndIndex = 0;
        }
        // If end index is too high.
        if (e->transactionEndIndex > pg->entriesInUse)
        {
          e->transactionEndIndex = pg->entriesInUse;
        }
      }
    }
  }
  bb_clear(e->value.byteArr);
  if (ret == 0 && first)
  {
    if (e->transactionEndIndex == 0)
    {
      ret = cosem_setArray(e->value.byteArr, 0);
    }
    else
    {
      ret = cosem_setArray(e->value.byteArr, (uint16_t)(e->transactionEndIndex - e->transactionStartIndex + 1));
    }
  }
  if (ret == 0 && e->transactionEndIndex != 0)
  {
    // Loop items.
    uint32_t pos;
    gxtime tm;
    uint16_t pduSize;
    gxLoadProfileData lp;
    gxEventLogData event1;
    for (pos = e->transactionStartIndex - 1; pos != e->transactionEndIndex; ++pos)
    {
      pduSize = e->value.byteArr->size;
      // Load data from EEPROM.
      if (type == 0)
      {
        SERIALIZER_LOAD(SETTINGS_BUFFER_SIZE + (pos * sizeof(gxLoadProfileData)), sizeof(gxLoadProfileData), &lp);
        time_initUnix(&tm, lp.time);
        if ((ret = cosem_setStructure(e->value.byteArr, 2)) != 0 ||
            (ret = cosem_setDateTimeAsOctetString(e->value.byteArr, &tm)) != 0 ||
            (ret = cosem_setUInt16(e->value.byteArr, lp.activePowerL1)) != 0)
        {
          // Error is handled later.
        }
      }
      else
      {
        SERIALIZER_LOAD(SETTINGS_BUFFER_SIZE + LOAD_PROFILE_BUFFER_SIZE + (pos * sizeof(gxEventLogData)), sizeof(gxEventLogData), &event1);
        time_initUnix(&tm, event1.time);
        if ((ret = cosem_setStructure(e->value.byteArr, 2)) != 0 ||
            (ret = cosem_setDateTimeAsOctetString(e->value.byteArr, &tm)) != 0 ||
            (ret = cosem_setUInt16(e->value.byteArr, event1.event)) != 0)
        {
          // Error is handled later.
        }
      }
      if (ret != 0)
      {
        // Don't set error if PDU is full,
        if (ret == DLMS_ERROR_CODE_OUTOFMEMORY)
        {
          e->value.byteArr->size = pduSize;
          ret = 0;
        }
        else
        {
          break;
        }
        break;
      }
      ++e->transactionStartIndex;
    }
  }
  return ret;
}

/**
  Find start index and row count using start and end date time.

  settings: DLMS settings.
             Start time.
  type: Profile Generic type.
  e: Parameters
*/
int getProfileGenericDataByRangeFromRingBuffer(
    dlmsSettings *settings,
    unsigned char type,
    gxValueEventArg *e)
{
  gxtime start;
  gxtime end;
  uint32_t pos;
  uint32_t last = 0;
  int ret;
  gxObject *obj = NULL;
  short index;
  if ((ret = getRestrictingObject(settings, e, &obj, &index)) != 0 ||
      (ret = cosem_getDateTimeFromOctetString(e->parameters.byteArr, &start)) != 0 ||
      (ret = cosem_getDateTimeFromOctetString(e->parameters.byteArr, &end)) != 0)
  {
    return ret;
  }
  uint32_t s = time_toUnixTime2(&start);
  uint32_t l = time_toUnixTime2(&end);
  uint32_t t;
  gxLoadProfileData lp;
  gxEventLogData event1;
  gxProfileGeneric *p = (gxProfileGeneric *)e->target;
  for (pos = 0; pos != p->entriesInUse; ++pos)
  {
    // Load data from EEPROM.
    if (type == 0)
    {
      SERIALIZER_LOAD(SETTINGS_BUFFER_SIZE + (pos * sizeof(gxLoadProfileData)), sizeof(gxLoadProfileData), &lp);
      t = lp.time;
    }
    else
    {
      SERIALIZER_LOAD(SETTINGS_BUFFER_SIZE + LOAD_PROFILE_BUFFER_SIZE + (pos * sizeof(gxEventLogData)), sizeof(gxEventLogData), &event1);
      t = event1.time;
    }
    // If value is inside of start and end time.
    if (t >= s && t <= l)
    {
      if (last == 0)
      {
        // Save end position if we have only one row.
        e->transactionEndIndex = e->transactionStartIndex = 1 + pos;
      }
      else
      {
        if (last <= t)
        {
          e->transactionEndIndex = pos + 1;
        }
        else
        {
          // Index is one based, not zero.
          if (e->transactionEndIndex == 0)
          {
            ++e->transactionEndIndex;
          }
          e->transactionEndIndex += p->entriesInUse - 1;
          e->transactionStartIndex = pos;
          break;
        }
      }
      last = t;
    }
  }
  return ret;
}

/////////////////////////////////////////////////////////////////////////////
// Client has close the connection.
/////////////////////////////////////////////////////////////////////////////
int svr_disconnected(
    dlmsServerSettings *settings)
{
  GXTRACE(GET_STR_FROM_EEPROM("svr_disconnected"), NULL);
  if (hdlcChanged)
  {
    hdlcChanged = 0;
    // Communication speed is trace always because this is causing most of the problems.
    GXTRACE_INT(GET_STR_FROM_EEPROM("Communication speed"), getCommunicationSpeed());
    //    //Start to use new serial port settings.
    //    Serial.begin(getCommunicationSpeed());
    //    while (!Serial) {
    //      //  ; // wait for serial port to connect. Needed for native USB port only		//test_sz   �л����ڲ����ʣ�Ϊ�´�������׼��
    //    }
  }
  return 0;
}

// Get HDLC communication speed.
int32_t getCommunicationSpeed(void)
{
  int32_t ret = 9600;
  switch (hdlc.communicationSpeed)
  {
  case DLMS_BAUD_RATE_300:
    ret = 300;
    break;
  case DLMS_BAUD_RATE_600:
    ret = 600;
    break;
  case DLMS_BAUD_RATE_1200:
    ret = 1200;
    break;
  case DLMS_BAUD_RATE_2400:
    ret = 2400;
    break;
  case DLMS_BAUD_RATE_4800:
    ret = 4800;
    break;
  case DLMS_BAUD_RATE_9600:
    ret = 9600;
    break;
  case DLMS_BAUD_RATE_19200:
    ret = 19200;
    break;
  case DLMS_BAUD_RATE_38400:
    ret = 38400;
    break;
  case DLMS_BAUD_RATE_57600:
    ret = 57600;
    break;
  case DLMS_BAUD_RATE_115200:
    ret = 115200;
    break;
  }
  return ret;
}

int svr_findObject(
    dlmsSettings *settings,
    DLMS_OBJECT_TYPE objectType,
    int sn,
    unsigned char *ln,
    gxValueEventArg *e)
{
  GXTRACE_LN(GET_STR_FROM_EEPROM("findObject"), objectType, ln);
  if (objectType == DLMS_OBJECT_TYPE_ASSOCIATION_LOGICAL_NAME)
  {
    if (settings->authentication == DLMS_AUTHENTICATION_NONE)
    {
      e->target = BASE(associationNone);
    }
    else if (settings->authentication == DLMS_AUTHENTICATION_LOW)
    {
      e->target = BASE(associationLow);
    }
    else if (settings->authentication == DLMS_AUTHENTICATION_HIGH)
    {
      e->target = BASE(associationHigh);
    }
    else if (settings->authentication == DLMS_AUTHENTICATION_HIGH_GMAC)
    {
      e->target = BASE(associationHighGMac);
    }
  }
  return 0;
}

/////////////////////////////////////////////////////////////////////////////
// Client has try to made invalid connection. Password is incorrect.
/////////////////////////////////////////////////////////////////////////////
int svr_invalidConnection(dlmsServerSettings *settings)
{
  GXTRACE(GET_STR_FROM_EEPROM("svr_invalidConnection"), NULL);
  updateState(GURUX_EVENT_CODES_WRONG_PASSWORD);
  return 0;
}

DLMS_SOURCE_DIAGNOSTIC svr_validateAuthentication(
    dlmsServerSettings *settings,
    DLMS_AUTHENTICATION authentication,
    gxByteBuffer *password)
{
  GXTRACE(GET_STR_FROM_EEPROM("svr_validateAuthentication"), NULL);
  if (authentication == DLMS_AUTHENTICATION_NONE)
  {
    // Uncomment this if authentication is always required.
    // return DLMS_SOURCE_DIAGNOSTIC_AUTHENTICATION_MECHANISM_NAME_REQUIRED;
    return DLMS_SOURCE_DIAGNOSTIC_NONE;
  }
  // Check Low Level security..
  if (authentication == DLMS_AUTHENTICATION_LOW)
  {
    if (bb_compare(password, associationLow.secret.data, associationLow.secret.size) == 0)
    {
      GXTRACE(GET_STR_FROM_EEPROM("Invalid low level password."), (char *)password->data);
      return DLMS_SOURCE_DIAGNOSTIC_AUTHENTICATION_FAILURE;
    }
    GXTRACE(GET_STR_FROM_EEPROM("Valid low level password."), (char *)password->data);
  }
  // High authentication levels are check on phase two.
  return DLMS_SOURCE_DIAGNOSTIC_NONE;
}

/**
  Find restricting object.
*/
int getRestrictingObject(dlmsSettings *settings, gxValueEventArg *e, gxObject **obj, short *index)
{
  int ret;
  unsigned char ln[6];
  uint16_t ot;
  signed char aIndex;
  uint16_t dIndex;
  if ((ret = cosem_checkStructure(e->parameters.byteArr, 4)) == 0 &&
      (ret = cosem_checkStructure(e->parameters.byteArr, 4)) == 0 &&
      (ret = cosem_getUInt16(e->parameters.byteArr, &ot)) == 0 &&
      (ret = cosem_getOctetString2(e->parameters.byteArr, ln, 6, NULL)) == 0 &&
      (ret = cosem_getInt8(e->parameters.byteArr, &aIndex)) == 0 &&
      (ret = cosem_getUInt16(e->parameters.byteArr, &dIndex)) == 0)
  {
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// Returns current time.
// Get current time.
// Because there is no clock, clock object keeps base time and uptime is added to that.
///////////////////////////////////////////////////////////////////////
void time_now(gxtime *value, unsigned char meterTime)
{
#ifdef USE_TIME_INTERRUPT
  value = &clock1.time;
#else
  uint32_t offset = time_current();
  time_initUnix(value, offset);
  // If date time is wanted in meter time, not in utc time.
  if (meterTime)
  {
    clock_utcToMeterTime(&clock1, value);
  }
#endif // USE_TIME_INTERRUPT
}

///////////////////////////////////////////////////////////////////////
// Write trace to the serial port.
//
// This can be used for debugging.
///////////////////////////////////////////////////////////////////////
void GXTRACE(const char *str, const char *data)
{
}

///////////////////////////////////////////////////////////////////////
// Write trace to the serial port.
//
// This can be used for debugging.
///////////////////////////////////////////////////////////////////////
void GXTRACE_INT(const char *str, int32_t value)
{
	
}

///////////////////////////////////////////////////////////////////////
// Write trace to the serial port.
//
// This can be used for debugging.
///////////////////////////////////////////////////////////////////////
void GXTRACE_LN(const char *str, uint16_t type, unsigned char *ln)
{
}

///////////////////////////////////////////////////////////////////////
// This method adds example Logical Name Association object.
///////////////////////////////////////////////////////////////////////
int addAssociationNone(void)
{
  int ret;
  const unsigned char ln[6] = {0, 0, 40, 0, 1, 255};
  if ((ret = INIT_OBJECT(associationNone, DLMS_OBJECT_TYPE_ASSOCIATION_LOGICAL_NAME, ln)) == 0)
  {
    // All objects are shown also without authentication.
    OA_ATTACH(associationNone.objectList, ALL_OBJECTS);
    // Uncomment this if you want to show only part of the objects without authentication.
    // OA_ATTACH(associationNone.objectList, NONE_OBJECTS);
    associationNone.authenticationMechanismName.mechanismId = DLMS_AUTHENTICATION_NONE;
    associationNone.clientSAP = 0x10; //test_sz   0x10;
    // Max PDU is half of PDU size. This is for demonstration purposes only.
    associationNone.xDLMSContextInfo.maxSendPduSize = associationNone.xDLMSContextInfo.maxReceivePduSize = PDU_BUFFER_SIZE / 2;
    associationNone.xDLMSContextInfo.conformance = DLMS_CONFORMANCE_GET;
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// This method adds example Logical Name Association object.
///////////////////////////////////////////////////////////////////////
int addAssociationLow(void)
{
  int ret;
  const unsigned char ln[6] = {0, 0, 40, 0, 2, 255};
  static unsigned char SECRET[20];
  if ((ret = INIT_OBJECT(associationLow, DLMS_OBJECT_TYPE_ASSOCIATION_LOGICAL_NAME, ln)) == 0)
  {
    BB_ATTACH(associationLow.secret, SECRET, 0);
    // Only Logical Device Name is add to this Association View.
    OA_ATTACH(associationLow.objectList, ALL_OBJECTS);
    associationLow.authenticationMechanismName.mechanismId = DLMS_AUTHENTICATION_LOW;
    associationLow.clientSAP = 0x11;
    associationLow.xDLMSContextInfo.maxSendPduSize = associationLow.xDLMSContextInfo.maxReceivePduSize = PDU_BUFFER_SIZE;
    associationLow.xDLMSContextInfo.conformance = (DLMS_CONFORMANCE)(DLMS_CONFORMANCE_BLOCK_TRANSFER_WITH_ACTION |
                                                                     DLMS_CONFORMANCE_BLOCK_TRANSFER_WITH_SET_OR_WRITE |
                                                                     DLMS_CONFORMANCE_BLOCK_TRANSFER_WITH_GET_OR_READ |
                                                                     DLMS_CONFORMANCE_SET |
                                                                     DLMS_CONFORMANCE_SELECTIVE_ACCESS |
                                                                     DLMS_CONFORMANCE_ACTION |
                                                                     DLMS_CONFORMANCE_MULTIPLE_REFERENCES |
                                                                     DLMS_CONFORMANCE_GET);
    memcpy((char *)SECRET, "Gurux", 5);
    associationLow.secret.size = 5;
#ifndef DLMS_IGNORE_OBJECT_POINTERS
    associationLow.securitySetup = &securitySetupLow;
#else
    memcpy(associationLow.securitySetupReference, securitySetupLow.base.logicalName, 6);
#endif // DLMS_IGNORE_OBJECT_POINTERS
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// This method adds example Logical Name Association object for High authentication.
//  UA in Indian standard.
///////////////////////////////////////////////////////////////////////
int addAssociationHigh(void)
{
  int ret;
  static unsigned char SECRET[20];
  // Dedicated key.
  static unsigned char CYPHERING_INFO[16] = {0};
  const unsigned char ln[6] = {0, 0, 40, 0, 3, 255};
  if ((ret = INIT_OBJECT(associationHigh, DLMS_OBJECT_TYPE_ASSOCIATION_LOGICAL_NAME, ln)) == 0)
  {
    associationHigh.authenticationMechanismName.mechanismId = DLMS_AUTHENTICATION_HIGH;
    OA_ATTACH(associationHigh.objectList, ALL_OBJECTS);
    BB_ATTACH(associationHigh.xDLMSContextInfo.cypheringInfo, CYPHERING_INFO, 0);
    associationHigh.clientSAP = 0x12;
    associationHigh.xDLMSContextInfo.maxSendPduSize = associationHigh.xDLMSContextInfo.maxReceivePduSize = PDU_BUFFER_SIZE;
    associationHigh.xDLMSContextInfo.conformance = (DLMS_CONFORMANCE)(DLMS_CONFORMANCE_BLOCK_TRANSFER_WITH_ACTION |
                                                                      DLMS_CONFORMANCE_BLOCK_TRANSFER_WITH_SET_OR_WRITE |
                                                                      DLMS_CONFORMANCE_BLOCK_TRANSFER_WITH_GET_OR_READ |
                                                                      DLMS_CONFORMANCE_SET |
                                                                      DLMS_CONFORMANCE_SELECTIVE_ACCESS |
                                                                      DLMS_CONFORMANCE_ACTION |
                                                                      DLMS_CONFORMANCE_MULTIPLE_REFERENCES |
                                                                      DLMS_CONFORMANCE_GET);
    BB_ATTACH(associationHigh.secret, SECRET, 0);
    memcpy((char *)SECRET, "Gurux", 5);
    associationHigh.secret.size = 5;
#ifndef DLMS_IGNORE_OBJECT_POINTERS
    associationHigh.securitySetup = &securitySetupHigh;
#else
    memcpy(associationHigh.securitySetupReference, securitySetupHigh.base.logicalName, 6);
#endif // DLMS_IGNORE_OBJECT_POINTERS
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// This method adds example Logical Name Association object for GMAC High authentication.
//  UA in Indian standard.
///////////////////////////////////////////////////////////////////////
int addAssociationHighGMac(void)
{
  int ret;
  // If you are getting 'gxUser' does not name a type; did you mean 'gxKey'?
  // Uncomment #define DLMS_IGNORE_MALLOC from gxignore.h
  // This error is coming because this example is not using malloc
  // and there are no way to give compiler arguments in Arduino IDE.

  // Dedicated key.
  static unsigned char CYPHERING_INFO[16] = {0};
  const unsigned char ln[6] = {0, 0, 40, 0, 4, 255};
  if ((ret = INIT_OBJECT(associationHighGMac, DLMS_OBJECT_TYPE_ASSOCIATION_LOGICAL_NAME, ln)) == 0)
  {
    associationHighGMac.authenticationMechanismName.mechanismId = DLMS_AUTHENTICATION_HIGH_GMAC;
    OA_ATTACH(associationHighGMac.objectList, ALL_OBJECTS);
    BB_ATTACH(associationHighGMac.xDLMSContextInfo.cypheringInfo, CYPHERING_INFO, 0);
    associationHighGMac.clientSAP = 0x30;  //test_sz   0x1;
    associationHighGMac.xDLMSContextInfo.maxSendPduSize = associationHighGMac.xDLMSContextInfo.maxReceivePduSize = PDU_BUFFER_SIZE;
    associationHighGMac.xDLMSContextInfo.conformance = (DLMS_CONFORMANCE)(DLMS_CONFORMANCE_BLOCK_TRANSFER_WITH_ACTION |
                                                                          DLMS_CONFORMANCE_BLOCK_TRANSFER_WITH_SET_OR_WRITE |
                                                                          DLMS_CONFORMANCE_BLOCK_TRANSFER_WITH_GET_OR_READ |
                                                                          DLMS_CONFORMANCE_SET |
                                                                          DLMS_CONFORMANCE_SELECTIVE_ACCESS |
                                                                          DLMS_CONFORMANCE_ACTION |
                                                                          DLMS_CONFORMANCE_MULTIPLE_REFERENCES |
                                                                          DLMS_CONFORMANCE_GET);
    // GMAC authentication don't need password.
#ifndef DLMS_IGNORE_OBJECT_POINTERS
    associationHighGMac.securitySetup = &securitySetupHigh;
#else
    memcpy(associationHighGMac.securitySetupReference, securitySetupHigh.base.logicalName, 6);
#endif // DLMS_IGNORE_OBJECT_POINTERS
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// This method adds security setup object for Low authentication.
///////////////////////////////////////////////////////////////////////
int addSecuritySetupLow(void)
{
  int ret;
  // Define client system title.
  static unsigned char CLIENT_SYSTEM_TITLE[8] = {0};
  const unsigned char ln[6] = {0, 0, 43, 0, 1, 255};
  if ((ret = INIT_OBJECT(securitySetupLow, DLMS_OBJECT_TYPE_SECURITY_SETUP, ln)) == 0)
  {
    BB_ATTACH(securitySetupLow.serverSystemTitle, SERVER_SYSTEM_TITLE, 8);
    BB_ATTACH(securitySetupLow.clientSystemTitle, CLIENT_SYSTEM_TITLE, 8);
    securitySetupLow.securityPolicy = DLMS_SECURITY_POLICY_NOTHING;
    securitySetupLow.securitySuite = DLMS_SECURITY_SUITE_V0;
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// This method adds security setup object for High authentication.
///////////////////////////////////////////////////////////////////////
int addSecuritySetupHigh(void)
{
  int ret;
  // Define client system title.
  static unsigned char CLIENT_SYSTEM_TITLE[8] = {0};
  const unsigned char ln[6] = {0, 0, 43, 0, 2, 255};
  if ((ret = INIT_OBJECT(securitySetupHigh, DLMS_OBJECT_TYPE_SECURITY_SETUP, ln)) == 0)
  {
    BB_ATTACH(securitySetupHigh.serverSystemTitle, SERVER_SYSTEM_TITLE, 8);
    BB_ATTACH(securitySetupHigh.clientSystemTitle, CLIENT_SYSTEM_TITLE, 8);
    securitySetupHigh.securityPolicy = DLMS_SECURITY_POLICY_NOTHING;
    securitySetupHigh.securitySuite = DLMS_SECURITY_SUITE_V0;
  }
  return ret;
}

#ifndef DLMS_IGNORE_MALLOC

#define GX_OCTET_STRING(X, VALUE_, SIZE_) GX_UNION2(&X, pVal = VALUE_, (DLMS_DATA_TYPE)(DLMS_DATA_TYPE_BYREF | DLMS_DATA_TYPE_OCTET_STRING), SIZE_, sizeof(VALUE_))
#define GX_UNION2(X, Y, Z, S, C) \
  (X)->size = S;                 \
  (X)->capacity = C;             \
  V_VT(X) = Z;                   \
  (X)->Y
#endif // DLMS_IGNORE_MALLOC

///////////////////////////////////////////////////////////////////////
// Add Logical Device Name. 123456 is meter serial number.
///////////////////////////////////////////////////////////////////////
// COSEM Logical Device Name is defined as an octet-string of 16 octets.
// The first three octets uniquely identify the manufacturer of the device and it corresponds
// to the manufacturer's identification in IEC 62056-21.
// The following 13 octets are assigned by the manufacturer.
// The manufacturer is responsible for guaranteeing the uniqueness of these octets.
int addLogicalDeviceName(void)
{
  int ret;
  const unsigned char ln[6] = {0, 0, 42, 0, 0, 255};
  if ((ret = INIT_OBJECT(ldn, DLMS_OBJECT_TYPE_DATA, ln)) == 0)
  {
    sprintf(LDN, "%s%.13lu", FLAG_ID, (unsigned long)SERIAL_NUMBER);
    GX_OCTET_STRING(ldn.value, LDN, sizeof(LDN));
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// MeterSerialNumber.
// This is used to add MeterSerialNumber.
int addMeterSerialNumber(void)
{
  int ret;
  const unsigned char ln[6] = {0, 0, 96, 1, 0, 255};
  if ((ret = INIT_OBJECT(MeterSerialNumber, DLMS_OBJECT_TYPE_DATA, ln)) == 0)
  {		
			sprintf(MeterSerialNumberValue,"%s",MeterSerialNumber_ID);
		
			GX_OCTET_STRING(MeterSerialNumber.value, &MeterSerialNumberValue, 12); 
//			Server_assingMeterSerialNumber(&MeterSerialNumber.value);
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
//  Voltage.
// This is used to add Voltage.
int addVoltage(void)
{
  int ret;
  const unsigned char ln[6] = {1, 0, 32, 7, 0, 255};
  if ((ret = INIT_OBJECT(Voltage,DLMS_OBJECT_TYPE_REGISTER, ln)) == 0)
  {		
			GX_FLOAT_BYREF(Voltage.value, MainData.em_value.Va);
			//GX_OCTET_STRING(Voltage.value, &MainData.Voltage, sizeof(MainData.Voltage)); 
		  Voltage.scaler = 0;
			Voltage.unit = 35;
  }
  return ret;
}
///////////////////////////////////////////////////////////////////////
//  PhaseCurrent.
// This is used to add PhaseCurrent.
int addPhaseCurrent(void)
{
  int ret;
  const unsigned char ln[6] = {1, 0, 31, 7, 0, 255};
  if ((ret = INIT_OBJECT(PhaseCurrent,DLMS_OBJECT_TYPE_REGISTER, ln)) == 0)
  {		
			GX_FLOAT_BYREF(PhaseCurrent.value, MainData.em_value.Ia);
			//GX_OCTET_STRING(PhaseCurrent.value, &MainData.PhaseCurrent, sizeof(MainData.PhaseCurrent)); 
			PhaseCurrent.scaler = 0;
			PhaseCurrent.unit = 33;
  }
  return ret;
}
///////////////////////////////////////////////////////////////////////
//  NeutralCurrent.
// This is used to add NeutralCurrent.
int addNeutralCurrent(void)
{
  int ret;
  const unsigned char ln[6] = {1, 0, 91, 7, 0, 255};
  if ((ret = INIT_OBJECT(NeutralCurrent,DLMS_OBJECT_TYPE_REGISTER, ln)) == 0)
  {		
			GX_FLOAT_BYREF(NeutralCurrent.value, MainData.em_value.Ib);
			//GX_OCTET_STRING(NeutralCurrent.value, &MainData.NeutralCurrent, sizeof(MainData.NeutralCurrent));
			NeutralCurrent.scaler = 0;
			NeutralCurrent.unit = 33;		
  }
  return ret;
}
///////////////////////////////////////////////////////////////////////
//  PowerFactor.
// This is used to add PowerFactor.
int addPowerFactor(void)
{
  int ret;
  const unsigned char ln[6] = {1, 0, 33, 7, 0, 255};
  if ((ret = INIT_OBJECT(PowerFactor,DLMS_OBJECT_TYPE_REGISTER, ln)) == 0)
  {		
			GX_FLOAT_BYREF(PowerFactor.value, MainData.em_value.powerfactor);
			//GX_OCTET_STRING(PowerFactor.value, &MainData.PowerFactor, sizeof(MainData.PowerFactor)); 
			PowerFactor.scaler = 0;
			PowerFactor.unit = 0;
  }
  return ret;
}
///////////////////////////////////////////////////////////////////////
//  Frequency.
// This is used to add Frequency.
int addFrequency(void)
{
  int ret;
  const unsigned char ln[6] = {1, 0, 34, 7, 0, 255};
  if ((ret = INIT_OBJECT(Frequency,DLMS_OBJECT_TYPE_REGISTER, ln)) == 0)
  {		
			GX_FLOAT_BYREF(Frequency.value, MainData.em_value.frequency);
			//GX_OCTET_STRING(Frequency.value, &MainData.Frequency, sizeof(MainData.Frequency)); 
			Frequency.scaler = 0;
			Frequency.unit = 44;
  }
  return ret;
}
///////////////////////////////////////////////////////////////////////
//  Power.
// This is used to add Power.
int addPower(void)
{
  int ret;
  const unsigned char ln[6] = {1, 0, 1, 7, 0, 255};
  if ((ret = INIT_OBJECT(Power,DLMS_OBJECT_TYPE_REGISTER, ln)) == 0)
  {		
			GX_FLOAT_BYREF(Power.value, MainData.em_value.Pa);
			//GX_OCTET_STRING(Power.value, &MainData.Power, sizeof(MainData.Power)); 
			Power.scaler = 0;
			Power.unit = 27;
  }
  return ret;
}

/////////////////////////////////////////////////////////////////////
//  Cum_MD.
// This is used to add Cum_MD.
int addCum_MD(void)
{
  int ret;
  const unsigned char ln[6] = {1,0,1,6,0,255};
  if ((ret = INIT_OBJECT(Cum_MD,DLMS_OBJECT_TYPE_EXTENDED_REGISTER, ln)) == 0)
  {		
			GX_FLOAT_BYREF(Cum_MD.value, MainData.all_energy.Cum_MD.MD);
			//GX_OCTET_STRING(Power.value, &MainData.Power, sizeof(MainData.Power)); 
			time_init(&Cum_MD.captureTime, 2023, 10,17,15,45,12,0,0);
			Cum_MD.scaler = 0;
			Cum_MD.unit = 1;
  }
  return ret;
}
  
///////////////////////////////////////////////////////////////////////
////  activityCalendarActiveTime.
//// This is used to add activityCalendarActiveTime.

//int addactivityCalendarActiveTime(void)
//{
//    int ret;
//    gxWeekProfile* wp;
//    //Define active calendar name.
//    static unsigned char ACTIVE_CALENDAR_NAME[20];
//    //Define passive calendar name.
//    static unsigned char PASSIVE_CALENDAR_NAME[20];
//    static gxSeasonProfile ACTIVE_SEASON_PROFILE[10];
//    static gxSeasonProfile PASSIVE_SEASON_PROFILE[10];
//    static gxWeekProfile ACTIVE_WEEK_PROFILE[10];
//    static gxWeekProfile PASSIVE_WEEK_PROFILE[10];
//    static gxDayProfile ACTIVE_DAY_PROFILE[3];
//    static gxDayProfile PASSIVE_DAY_PROFILE[3];
//    //Own day profile action for each day profile.
//    static gxDayProfileAction ACTIVE_DAY_PROFILE_ACTIONS1[10];
//    static gxDayProfileAction ACTIVE_DAY_PROFILE_ACTIONS2[10];
//    static gxDayProfileAction ACTIVE_DAY_PROFILE_ACTIONS3[10];
//    static gxDayProfileAction PASSIVE_DAY_PROFILE_ACTIONS1[10];
//    static gxDayProfileAction PASSIVE_DAY_PROFILE_ACTIONS2[10];
//    static gxDayProfileAction PASSIVE_DAY_PROFILE_ACTIONS3[10];

//    const unsigned char ln[6] = { 0, 0, 13, 0, 0, 255 };
//    if ((ret = INIT_OBJECT(activityCalendarActiveTime, DLMS_OBJECT_TYPE_ACTIVITY_CALENDAR, ln)) == 0)
//    {
//        const char* activeSeasonName = "DST";
//        const char* passiveSeasonName = "Normal";
//        const char* WeekProfileName01 = "01";
//        const char* WeekProfileName02 = "02";
//        strcpy((char*)ACTIVE_CALENDAR_NAME, "DST");
//        strcpy((char*)PASSIVE_CALENDAR_NAME, "Passive");

//        BB_ATTACH(activityCalendarActiveTime.calendarNameActive,ACTIVE_CALENDAR_NAME, (unsigned short)strlen((const char*)ACTIVE_CALENDAR_NAME));

//        /////////////////////////////////////////////////////////////////////////
//        //Add active season profile.
//        ARR_ATTACH(activityCalendarActiveTime.seasonProfileActive, ACTIVE_SEASON_PROFILE, 1);
//        SET_OCTET_STRING(ACTIVE_SEASON_PROFILE[0].name, activeSeasonName, (unsigned short)strlen(activeSeasonName));
//        time_init(&ACTIVE_SEASON_PROFILE[0].start,(unsigned char)-1, 3, 31, (unsigned char)-1, (unsigned char)-1,(unsigned char) -1,(unsigned char) -1, -clock1.timeZone);
//        /////////////////////////////////////////////////////////////////////////
//        //Add week profile.
//        ARR_ATTACH(activityCalendarActiveTime.weekProfileTableActive, ACTIVE_WEEK_PROFILE, 1);
//        SET_OCTET_STRING(ACTIVE_WEEK_PROFILE[0].name, WeekProfileName01, (unsigned short)strlen(WeekProfileName01));
//        wp = &ACTIVE_WEEK_PROFILE[0];
//        wp->monday = wp->tuesday = wp->wednesday = wp->thursday = wp->friday = wp->saturday = wp->sunday = 1;
//        /////////////////////////////////////////////////////////////////////////
//        //Add active day profiles. There are max three day profiles where one is in use.
//        ARR_ATTACH(activityCalendarActiveTime.dayProfileTableActive, ACTIVE_DAY_PROFILE, 1);
//        ACTIVE_DAY_PROFILE[0].dayId = 1;
//        ARR_ATTACH(ACTIVE_DAY_PROFILE[0].daySchedules, ACTIVE_DAY_PROFILE_ACTIONS1, 0);
//        ARR_ATTACH(ACTIVE_DAY_PROFILE[1].daySchedules, ACTIVE_DAY_PROFILE_ACTIONS2, 0);
//        ARR_ATTACH(ACTIVE_DAY_PROFILE[2].daySchedules, ACTIVE_DAY_PROFILE_ACTIONS3, 0);
//        time_init(&ACTIVE_DAY_PROFILE_ACTIONS1[0].startTime, (unsigned char)-1,(unsigned char) -1,(unsigned char) -1, 0, 0, 0, 0, 0x8000);

//        /////////////////////////////////////////////////////////////////////////
//        //Add passive season profile.
//        BB_ATTACH(activityCalendarActiveTime.calendarNamePassive, PASSIVE_CALENDAR_NAME, (unsigned short)strlen((char*)PASSIVE_CALENDAR_NAME));
//        ARR_ATTACH(activityCalendarActiveTime.seasonProfilePassive, PASSIVE_SEASON_PROFILE, 1);
//        SET_OCTET_STRING(PASSIVE_SEASON_PROFILE[0].name, passiveSeasonName, (unsigned short)strlen(passiveSeasonName));
//        time_init(&PASSIVE_SEASON_PROFILE[0].start, (unsigned char)-1, 10, 30,(unsigned char) -1, (unsigned char)-1,(unsigned char) -1,(unsigned char) -1, -clock1.timeZone);

//        /////////////////////////////////////////////////////////////////////////
//        //Add week profile.
//        ARR_ATTACH(activityCalendarActiveTime.weekProfileTablePassive, PASSIVE_WEEK_PROFILE, 1);
//        SET_OCTET_STRING(PASSIVE_WEEK_PROFILE[0].name, WeekProfileName02, (unsigned short)strlen(WeekProfileName02));
//        wp = &PASSIVE_WEEK_PROFILE[0];
//        wp->monday = wp->tuesday = wp->wednesday = wp->thursday = wp->friday = wp->saturday = wp->sunday = 1;

//        /////////////////////////////////////////////////////////////////////////
//        //Add passive day profiles. There are max three day profiles where one is in use.
//        ARR_ATTACH(activityCalendarActiveTime.dayProfileTablePassive, PASSIVE_DAY_PROFILE, 1);
//        PASSIVE_DAY_PROFILE[0].dayId = 1;
//        ARR_ATTACH(PASSIVE_DAY_PROFILE[0].daySchedules, PASSIVE_DAY_PROFILE_ACTIONS1, 0);
//        ARR_ATTACH(PASSIVE_DAY_PROFILE[1].daySchedules, PASSIVE_DAY_PROFILE_ACTIONS2, 0);
//        ARR_ATTACH(PASSIVE_DAY_PROFILE[2].daySchedules, PASSIVE_DAY_PROFILE_ACTIONS3, 0);
//        time_init(&PASSIVE_DAY_PROFILE_ACTIONS1[0].startTime, (unsigned char)-1,(unsigned char) -1,(unsigned char) -1, 0, 0, 0, 0, 0x8000);
//    }
//    return ret;
//}

///////////////////////////////////////////////////////////////////////
//Add tariffication script table object.
///////////////////////////////////////////////////////////////////////
int addTarifficationScriptTable()
{
    int ret;
    static gxScript SCRIPTS[2] = { 0 };
    static gxScriptAction ACTIONS1[2] = { 0 };
    static gxScriptAction ACTIONS2[2] = { 0 };
    const unsigned char ln[6] = { 0, 0, 10, 0, 100, 255 };
    static unsigned char MASK1[MAX_REGISTER_ACTIVATION_MASK_NAME_LENGTH];
    static unsigned char MASK2[MAX_REGISTER_ACTIVATION_MASK_NAME_LENGTH];
    if ((ret = INIT_OBJECT(tarifficationScriptTable, DLMS_OBJECT_TYPE_SCRIPT_TABLE, ln)) == 0)
    {
        SCRIPTS[0].id = 1;
        SCRIPTS[1].id = 2;
        ARR_ATTACH(tarifficationScriptTable.scripts, SCRIPTS, 2);
        ARR_ATTACH(SCRIPTS[0].actions, ACTIONS1, 2);
        ACTIONS1[0].type = DLMS_SCRIPT_ACTION_TYPE_WRITE;
        ACTIONS1[0].target = BASE(registerActivation);
        ACTIONS1[0].index = 4;
        //Action data is register activation mask name (RATE1).
        strcat((char *)&MASK1, "RATE1");
        GX_OCTET_STRING(ACTIONS1[0].parameter, MASK1, 5);

        ACTIONS1[1].type = DLMS_SCRIPT_ACTION_TYPE_WRITE;
        ACTIONS1[1].target = BASE(currentlyActiveTariff);
        ACTIONS1[1].index = 2;
        //Action data is register activation mask name (RATE1).
        GX_OCTET_STRING(ACTIONS1[1].parameter,MASK1, (uint16_t)strlen((const char *)&MASK1));

        ARR_ATTACH(SCRIPTS[1].actions, ACTIONS2, 2);
        ACTIONS2[0].type = DLMS_SCRIPT_ACTION_TYPE_WRITE;
        ACTIONS2[0].target = BASE(registerActivation);
        ACTIONS2[0].index = 4;
        //Action data is register activation mask name (RATE2).
        strcat((char *)&MASK2, "RATE2");
        GX_OCTET_STRING(ACTIONS2[0].parameter, MASK2, 5);

        ACTIONS2[1].type = DLMS_SCRIPT_ACTION_TYPE_WRITE;
        ACTIONS2[1].target = BASE(currentlyActiveTariff);
        ACTIONS2[1].index = 2;
        //Action data is register activation mask name (RATE2).
        GX_OCTET_STRING(ACTIONS2[1].parameter, MASK2, (uint16_t)strlen((const char *)&MASK2));
    }
    return ret;
}

///////////////////////////////////////////////////////////////////////
//Add register activation.
///////////////////////////////////////////////////////////////////////
int addRegisterActivation()
{
    int ret;
    static gxRegisterActivationMask MASK_LIST[5] = { 0 };
    static gxObject* REGISTER_ASSIGNMENT[10] = { 0 };
    static unsigned char ACTIVE_MASK[MAX_REGISTER_ACTIVATION_MASK_NAME_LENGTH] = { 0 };
    const unsigned char ln[6] = { 0, 0, 14, 0, 0, 255 };
    if ((ret = INIT_OBJECT(registerActivation, DLMS_OBJECT_TYPE_REGISTER_ACTIVATION, ln)) == 0)
    {
        BB_ATTACH(registerActivation.activeMask, ACTIVE_MASK, 0);
        bb_addString(&registerActivation.activeMask, "RATE1");
        REGISTER_ASSIGNMENT[0] = BASE(activePowerL1);
        REGISTER_ASSIGNMENT[1] = BASE(activePowerL1);
        ARR_ATTACH(registerActivation.registerAssignment, REGISTER_ASSIGNMENT, 2);
        ARR_ATTACH(registerActivation.maskList, MASK_LIST, 2);
        strcpy((char*)MASK_LIST[0].name, "RATE1");
        MASK_LIST[0].length = (unsigned char)strlen((const char *)&(MASK_LIST[0].name));
        MASK_LIST[0].count = 2;
        MASK_LIST[0].indexes[0] = 1;
        MASK_LIST[0].indexes[1] = 2;
        strcpy((char*)MASK_LIST[1].name, "RATE2");
        MASK_LIST[1].length = (unsigned char)strlen((const char *)&(MASK_LIST[1].name));
        MASK_LIST[1].count = 2;
        MASK_LIST[1].indexes[0] = 1;
        MASK_LIST[1].indexes[1] = 2;
    }
    return ret;
}

#define ACTIVE_CALENDAR_NAME 											MainData.ActivityCalendar.ACTIVE_CALENDAR_NAME
#define PASSIVE_CALENDAR_NAME 										MainData.ActivityCalendar.PASSIVE_CALENDAR_NAME
#define ACTIVE_SEASON_PROFILE 										MainData.ActivityCalendar.ACTIVE_SEASON_PROFILE
#define PASSIVE_SEASON_PROFILE 										MainData.ActivityCalendar.PASSIVE_SEASON_PROFILE
#define ACTIVE_WEEK_PROFILE 											MainData.ActivityCalendar.ACTIVE_WEEK_PROFILE
#define PASSIVE_WEEK_PROFILE 											MainData.ActivityCalendar.PASSIVE_WEEK_PROFILE
#define ACTIVE_DAY_PROFILE 												MainData.ActivityCalendar.ACTIVE_DAY_PROFILE
#define PASSIVE_DAY_PROFILE 											MainData.ActivityCalendar.PASSIVE_DAY_PROFILE
#define ACTIVE_DAY_PROFILE_ACTIONS1 							MainData.ActivityCalendar.ACTIVE_DAY_PROFILE_ACTIONS1
#define ACTIVE_DAY_PROFILE_ACTIONS2 							MainData.ActivityCalendar.ACTIVE_DAY_PROFILE_ACTIONS2
#define ACTIVE_DAY_PROFILE_ACTIONS3 							MainData.ActivityCalendar.ACTIVE_DAY_PROFILE_ACTIONS3
#define PASSIVE_DAY_PROFILE_ACTIONS1 							MainData.ActivityCalendar.PASSIVE_DAY_PROFILE_ACTIONS1
#define PASSIVE_DAY_PROFILE_ACTIONS2 							MainData.ActivityCalendar.PASSIVE_DAY_PROFILE_ACTIONS2
#define PASSIVE_DAY_PROFILE_ACTIONS3 							MainData.ActivityCalendar.PASSIVE_DAY_PROFILE_ACTIONS3
			
#define ActivityCalendarInit
///////////////////////////////////////////////////////////////////////
//Add Activity Calendar object.
///////////////////////////////////////////////////////////////////////
int addActivityCalendar()
{
    int ret;
    gxWeekProfile* wp;
    //Define active calendar name.
//    static unsigned char ACTIVE_CALENDAR_NAME[20] = { 0 };
//    //Define passive calendar name.
//    static unsigned char PASSIVE_CALENDAR_NAME[20] = { 0 };

//    static gxSeasonProfile ACTIVE_SEASON_PROFILE[10];
//    static gxSeasonProfile PASSIVE_SEASON_PROFILE[10];
//    static gxWeekProfile ACTIVE_WEEK_PROFILE[10];
//    static gxWeekProfile PASSIVE_WEEK_PROFILE[10];
//    static gxDayProfile ACTIVE_DAY_PROFILE[3];
//    static gxDayProfile PASSIVE_DAY_PROFILE[3];
//    //Own day profile action for each day profile.
//    static gxDayProfileAction ACTIVE_DAY_PROFILE_ACTIONS1[10];
//    static gxDayProfileAction ACTIVE_DAY_PROFILE_ACTIONS2[10];
//    static gxDayProfileAction ACTIVE_DAY_PROFILE_ACTIONS3[10];
//    static gxDayProfileAction PASSIVE_DAY_PROFILE_ACTIONS1[10];
//    static gxDayProfileAction PASSIVE_DAY_PROFILE_ACTIONS2[10];
//    static gxDayProfileAction PASSIVE_DAY_PROFILE_ACTIONS3[10];

    const unsigned char ln[6] = { 0,0,13,0,0,255 };
    if ((ret = INIT_OBJECT(activityCalendar, DLMS_OBJECT_TYPE_ACTIVITY_CALENDAR, ln)) == 0)
    {
        const char* activeSeasonName = "DST";
        const char* passiveSeasonName = "Normal";
        const char* WeekProfileName01 = "01";
        const char* WeekProfileName02 = "02";
        strcpy((char*)ACTIVE_CALENDAR_NAME, "DST");
        strcpy((char*)PASSIVE_CALENDAR_NAME, "Passive");
#ifdef ActivityCalendarInit
        BB_ATTACH(activityCalendar.calendarNameActive, ACTIVE_CALENDAR_NAME, (unsigned short)strlen((char*)ACTIVE_CALENDAR_NAME));
#endif
        ARR_ATTACH(activityCalendar.seasonProfileActive, ACTIVE_SEASON_PROFILE, 2);
        ARR_ATTACH(ACTIVE_DAY_PROFILE[0].daySchedules, ACTIVE_DAY_PROFILE_ACTIONS1, 3);
        ARR_ATTACH(ACTIVE_DAY_PROFILE[1].daySchedules, ACTIVE_DAY_PROFILE_ACTIONS2, 3);
        ARR_ATTACH(ACTIVE_DAY_PROFILE[2].daySchedules, ACTIVE_DAY_PROFILE_ACTIONS3, 0);
			
#ifdef ActivityCalendarInit
        time_init(&ACTIVE_DAY_PROFILE_ACTIONS1[0].startTime, 2022,1,1, 0, 0, 0, 0, 0x8000);
        time_init(&ACTIVE_DAY_PROFILE_ACTIONS1[1].startTime, 2022,1,1, 6, 0, 0, 0, 0x8000);
        time_init(&ACTIVE_DAY_PROFILE_ACTIONS1[2].startTime, 2022,1,1, 12, 0, 0, 0, 0x8000);
				time_init(&ACTIVE_DAY_PROFILE_ACTIONS1[3].startTime, 2022,1,1, 18, 0, 0, 0, 0x8000);
			
        time_init(&ACTIVE_DAY_PROFILE_ACTIONS2[0].startTime, 2022,1,1, 0, 0, 0, 0, 0x8000);
        time_init(&ACTIVE_DAY_PROFILE_ACTIONS2[1].startTime, 2022,1,1, 6, 0, 0, 0, 0x8000);
        time_init(&ACTIVE_DAY_PROFILE_ACTIONS2[2].startTime, 2022,1,1, 12, 0, 0, 0, 0x8000);
				time_init(&ACTIVE_DAY_PROFILE_ACTIONS2[3].startTime, 2022,1,1, 18, 0, 0, 0, 0x8000);
				
        /////////////////////////////////////////////////////////////////////////
        //Add active season profile when DST began.
        SET_OCTET_STRING(ACTIVE_SEASON_PROFILE[0].name, activeSeasonName, (unsigned short)strlen(activeSeasonName));
        SET_OCTET_STRING(ACTIVE_SEASON_PROFILE[0].weekName, WeekProfileName01, (unsigned short)strlen(WeekProfileName01));
				
        time_init(&ACTIVE_SEASON_PROFILE[0].start, 2021, 4, 1, 0, 0, 0, (unsigned char)-1, 0x8000);
#endif
        //Add week profile.
        ARR_ATTACH(activityCalendar.weekProfileTableActive, ACTIVE_WEEK_PROFILE, 2);
				
#ifdef ActivityCalendarInit				
				
        SET_OCTET_STRING(ACTIVE_WEEK_PROFILE[0].name, WeekProfileName01, (unsigned short)strlen(WeekProfileName01));
        wp = &ACTIVE_WEEK_PROFILE[0];
        wp->monday = wp->tuesday = wp->wednesday = wp->thursday = wp->friday = wp->saturday = wp->sunday = 1;
#endif

        //Add active day profiles. There are max three day profiles where one is in use.
        ARR_ATTACH(activityCalendar.dayProfileTableActive, ACTIVE_DAY_PROFILE, 2);
				
#ifdef ActivityCalendarInit						
        ACTIVE_DAY_PROFILE[0].dayId = 1;

        ACTIVE_DAY_PROFILE_ACTIONS1[0].script = BASE(tarifficationScriptTable);
        ACTIVE_DAY_PROFILE_ACTIONS1[0].scriptSelector = 1;
        ACTIVE_DAY_PROFILE_ACTIONS1[1].script = BASE(tarifficationScriptTable);
        ACTIVE_DAY_PROFILE_ACTIONS1[1].scriptSelector = 2;
        ACTIVE_DAY_PROFILE_ACTIONS1[2].script = BASE(tarifficationScriptTable);
        ACTIVE_DAY_PROFILE_ACTIONS1[2].scriptSelector = 3;
				ACTIVE_DAY_PROFILE_ACTIONS1[3].script = BASE(tarifficationScriptTable);
        ACTIVE_DAY_PROFILE_ACTIONS1[3].scriptSelector = 4;
				

        ACTIVE_DAY_PROFILE_ACTIONS2[0].script = BASE(tarifficationScriptTable);
        ACTIVE_DAY_PROFILE_ACTIONS2[0].scriptSelector = 1;
        ACTIVE_DAY_PROFILE_ACTIONS2[1].script = BASE(tarifficationScriptTable);
        ACTIVE_DAY_PROFILE_ACTIONS2[1].scriptSelector = 2;
        ACTIVE_DAY_PROFILE_ACTIONS2[2].script = BASE(tarifficationScriptTable);
        ACTIVE_DAY_PROFILE_ACTIONS2[2].scriptSelector = 3;
				ACTIVE_DAY_PROFILE_ACTIONS2[3].script = BASE(tarifficationScriptTable);
        ACTIVE_DAY_PROFILE_ACTIONS2[3].scriptSelector = 4;

        /////////////////////////////////////////////////////////////////////////
        //Add active season profile when normal times began.
        SET_OCTET_STRING(ACTIVE_SEASON_PROFILE[1].name, passiveSeasonName, (unsigned short)strlen(passiveSeasonName));
        SET_OCTET_STRING(ACTIVE_SEASON_PROFILE[1].weekName, WeekProfileName02, (unsigned short)strlen(WeekProfileName02));
        time_init(&ACTIVE_SEASON_PROFILE[1].start,2023, 11, 1, 0, 0, 0, (unsigned char)-1, 0x8000);

        /////////////////////////////////////////////////////////////////////////
        //Add week profile.
        SET_OCTET_STRING(ACTIVE_WEEK_PROFILE[1].name, WeekProfileName02, (unsigned short)strlen(WeekProfileName02));
        wp = &ACTIVE_WEEK_PROFILE[1];
        wp->monday = wp->tuesday = wp->wednesday = wp->thursday = wp->friday = wp->saturday = wp->sunday = 2;

        /////////////////////////////////////////////////////////////////////////
        //Add passive day profiles. There are max three day profiles where one is in use.
        ACTIVE_DAY_PROFILE[1].dayId = 2;
        /////////////////////////////////////////////////////////////////////////
        //Add passive calendar.
        BB_ATTACH(activityCalendar.calendarNamePassive, PASSIVE_CALENDAR_NAME, (unsigned short)strlen((char*)PASSIVE_CALENDAR_NAME));
				
#endif				
				
        ARR_ATTACH(activityCalendar.seasonProfilePassive, PASSIVE_SEASON_PROFILE, 0);
        ARR_ATTACH(activityCalendar.weekProfileTablePassive, PASSIVE_WEEK_PROFILE, 0);
        ARR_ATTACH(activityCalendar.dayProfileTablePassive, PASSIVE_DAY_PROFILE, 0);
        ARR_ATTACH(PASSIVE_DAY_PROFILE[0].daySchedules, PASSIVE_DAY_PROFILE_ACTIONS1, 0);
        ARR_ATTACH(PASSIVE_DAY_PROFILE[1].daySchedules, PASSIVE_DAY_PROFILE_ACTIONS2, 0);
        ARR_ATTACH(PASSIVE_DAY_PROFILE[2].daySchedules, PASSIVE_DAY_PROFILE_ACTIONS3, 0);
				
#ifdef ActivityCalendarInit					
        time_init(&PASSIVE_DAY_PROFILE_ACTIONS1[0].startTime, (unsigned char)-1,(unsigned char) -1,(unsigned char) -1, 0, 0, 0, 0, 0x8000);
#endif		
        //Activate passive calendar is not called.
        time_init(&activityCalendar.time,2025, 4, 1, 12, 0, (unsigned char)-1, (unsigned char)-1, 0x8000);
        //The season profile is sorted according to start date (in increasing order).
        ret = cosem_orderSeasonProfile(&activityCalendar.seasonProfileActive);
#ifdef ActivityCalendarInit				
//				DataLayer_operation(MAINDATA_WRITE,DATALAYER_OPERATION_ACTIVITY_CALENDAR);
#endif
    }
    return ret;
}

///////////////////////////////////////////////////////////////////////
//Add Optical Port Setup object.
///////////////////////////////////////////////////////////////////////
int addSpecialDaysTable()
{
    int ret;
    static gxSpecialDay DAYS[10];
    const unsigned char ln[6] = { 0, 0, 11, 0, 0, 255 };
    if ((ret = INIT_OBJECT(specialDaysTable, DLMS_OBJECT_TYPE_SPECIAL_DAYS_TABLE, ln)) == 0)
    {
        //Add new year using Gregorian (Julian) calendar.
        DAYS[0].index = 0;
        time_init(&DAYS[0].date,(unsigned char) -1, 1, 1, (unsigned char)-1, (unsigned char)-1, (unsigned char)-1,(unsigned char) -1, 0x8000);
        DAYS[0].dayId = 3;
        //Add special exact day.
        DAYS[1].index = 1;
        time_init(&DAYS[1].date, 2021, 6, 3, (unsigned char)-1, (unsigned char)-1, (unsigned char)-1, (unsigned char)-1, 0x8000);
        DAYS[1].dayId = 3;
        ARR_ATTACH(specialDaysTable.entries, DAYS, 2);
    }
    return ret;
}

//Add Currently active tariff object.
int addCurrentlyActiveTariff()
{
    int ret;
    static unsigned char TARIFF[10];
    const unsigned char ln[6] = { 0, 0, 96, 14, 0, 255 };
    if ((ret = INIT_OBJECT(currentlyActiveTariff, DLMS_OBJECT_TYPE_DATA, ln)) == 0)
    {
        GX_OCTET_STRING(currentlyActiveTariff.value, TARIFF, 0);
    }
    return ret;
}

///////////////////////////////////////////////////////////////////////
//Add limiter object.
///////////////////////////////////////////////////////////////////////
int addLimiter()
{
    int ret;
    static uint16_t GROUPS[10] = { 0 };
    const unsigned char ln[6] = { 0,0,17,0,0,255 };
    if ((ret = INIT_OBJECT(limiter, DLMS_OBJECT_TYPE_LIMITER, ln)) == 0)
    {
        limiter.monitoredValue = BASE(activePowerL1);
        limiter.selectedAttributeIndex = 2;
        //Add emergency profile group IDs.
        GROUPS[0] = 1;
        GROUPS[1] = 2;   
        ARR_ATTACH(limiter.emergencyProfileGroupIDs, GROUPS, 2);	//test_sz   ԭ������� VA_ATTACH  �б������о�arr���Ҳ��������
    }
    return ret;
}


//GX_STRUCT
//DLMS_OBJECT_TYPE_EXTENDED_REGISTER
///////////////////////////////////////////////////////////////////////
// User can read content of the EEPROM. This is for debugging purposes only.
int addEeprom(void)
{
  int ret;
  const unsigned char ln[6] = {0, 128, 0, 0, 0, 255};
  if ((ret = INIT_OBJECT(eeprom, DLMS_OBJECT_TYPE_DATA, ln)) == 0)
  {
    eeprom.value.vt = DLMS_DATA_TYPE_OCTET_STRING;
  }
  return ret;
} 
		
// Add event code object.
int addEventCode(void)
{		
  int ret;
  const unsigned char ln[6] = {0, 0, 96, 11, 0, 255};
  if ((ret = INIT_OBJECT(eventCode, DLMS_OBJECT_TYPE_DATA, ln)) == 0)
  {
    GX_UINT16(eventCode.value) = 0;
  }
  return ret;
}  
		
// Add unix time object.
int addUnixTime(void)
{
  int ret;
  const unsigned char ln[6] = {0, 0, 1, 1, 0, 255};
  if ((ret = INIT_OBJECT(unixTime, DLMS_OBJECT_TYPE_DATA, ln)) == 0)
  {
    // Set initial value.
    GX_UINT32(unixTime.value) = 0;
  }
  return ret;
}
 
// Add invocation counter object.
int addInvocationCounter(void)
{
  int ret;
  const unsigned char ln[6] = {0, 0, 43, 1, 0, 255};
  if ((ret = INIT_OBJECT(invocationCounter, DLMS_OBJECT_TYPE_DATA, ln)) == 0)
  {
    // Initial invocation counter value.
    GX_UINT32_BYREF(invocationCounter.value, securitySetupHigh.minimumInvocationCounter);
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// Is meter in test mode.
// This is used to serialize the data and it's not in association view.
int addTestMode(void)
{
  int ret;
  const unsigned char ln[6] = {0, 2, 43, 1, 3, 255};
  if ((ret = INIT_OBJECT(testMode, DLMS_OBJECT_TYPE_DATA, ln)) == 0)
  {
    GX_BOOL(testMode.value) = 1;
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// BlockCipher key.
// This is used to serialize the data and it's not in association view.
int addBlockCipherKey(void)
{
  int ret;
  const unsigned char ln[6] = {0, 128, 2, 0, 0, 255};
  if ((ret = INIT_OBJECT(blockCipherKey, DLMS_OBJECT_TYPE_DATA, ln)) == 0)
  {
    Server_assingBlockCipherKey(&blockCipherKey.value);
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// Authentication key.
// This is used to serialize the data and it's not in association view.
int addAuthenticationKey(void)
{
  int ret;
  const unsigned char ln[6] = {0, 128, 3, 0, 0, 255};
  if ((ret = INIT_OBJECT(authenticationKey, DLMS_OBJECT_TYPE_DATA, ln)) == 0)
  {
    Server_assingAuthenticationKey(&authenticationKey.value);
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// Kek.
// This is used to serialize the data and it's not in association view.
int addKek(void)
{
  int ret;
  const unsigned char ln[6] = {0, 128, 4, 0, 0, 255};
  if ((ret = INIT_OBJECT(kek, DLMS_OBJECT_TYPE_DATA, ln)) == 0)
  {
    Server_assingAuthenticationKey(&kek.value);
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// Server Invocation Counter.
// This is used to serialize the data and it's not in association view.
int addServerInvocationCounter(void)
{
  int ret;
  const unsigned char ln[6] = {0, 128, 5, 0, 0, 255};
  if ((ret = INIT_OBJECT(serverInvocationCounter, DLMS_OBJECT_TYPE_DATA, ln)) == 0)
  {
    Server_assignServerInvocationCounter(&serverInvocationCounter.value);
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// Add push setup object. (On Connectivity)
///////////////////////////////////////////////////////////////////////
int addPushSetup(void)
{
  int ret;
  const unsigned char ln[6] = {0, 0, 25, 9, 0, 255};
  static gxTimePair COMMUNICATION_WINDOW[10];
  static unsigned char DESTINATION[20] = {0};
  static gxTarget PUSH_OBJECTS[6];
  if ((ret = INIT_OBJECT(pushSetup, DLMS_OBJECT_TYPE_PUSH_SETUP, ln)) == 0)
  {
    pushSetup.service = DLMS_SERVICE_TYPE_HDLC;
    BB_ATTACH(pushSetup.destination, DESTINATION, 0);
    ARR_ATTACH(pushSetup.communicationWindow, COMMUNICATION_WINDOW, 2);
    ARR_ATTACH(pushSetup.pushObjectList, PUSH_OBJECTS, 2);
    // This push is sent every minute, but max 10 seconds over.
    time_init(&COMMUNICATION_WINDOW[0].first, (unsigned char)-1, (unsigned char)-1, (unsigned char)-1, (unsigned char)-1, (unsigned char)-1, (unsigned char)0, (unsigned char)0, (unsigned char)0);
    time_init(&COMMUNICATION_WINDOW[0].second, (unsigned char)-1, (unsigned char)-1, (unsigned char)-1, (unsigned char)-1, (unsigned char)-1, (unsigned char)10, (unsigned char)0, (unsigned char)0);
    // This push is sent every half minute, but max 40 seconds over.
    time_init(&COMMUNICATION_WINDOW[1].first, (unsigned char)-1, (unsigned char)-1, (unsigned char)-1, (unsigned char)-1, (unsigned char)-1, (unsigned char)30, (unsigned char)0, (unsigned char)0);
    time_init(&COMMUNICATION_WINDOW[1].second, (unsigned char)-1, (unsigned char)-1, (unsigned char)-1, (unsigned char)-1, (unsigned char)-1, (unsigned char)40, (unsigned char)0, (unsigned char)0);
    // Add logical device name.
    PUSH_OBJECTS[0].target = BASE(ldn);
    PUSH_OBJECTS[0].attributeIndex = 2;
    PUSH_OBJECTS[0].dataIndex = 0;
    // Add push object logical name. This is needed to tell structure of data to the Push listener.
    // Also capture object list can be used here.
    PUSH_OBJECTS[1].target = BASE(pushSetup);
    PUSH_OBJECTS[1].attributeIndex = 1;
    PUSH_OBJECTS[1].dataIndex = 0;
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// This method adds example clock object.
///////////////////////////////////////////////////////////////////////
int addClockObject(void)
{
  int ret = 0;
  // Add default clock. Clock's Logical Name is 0.0.1.0.0.255.
  const unsigned char ln[6] = {0, 0, 1, 0, 0, 255};
  if ((ret = INIT_OBJECT(clock1, DLMS_OBJECT_TYPE_CLOCK, ln)) == 0)
  {
    // Set default values.
    time_init(&clock1.begin, (unsigned char)-1, 3, (unsigned char)-1, 2, 0, 0, 0, 0);
    clock1.begin.extraInfo = DLMS_DATE_TIME_EXTRA_INFO_LAST_DAY;
    time_init(&clock1.end, (unsigned char)-1, 10, (unsigned char)-1, 3, 0, 0, 0, 0);
    clock1.end.extraInfo = DLMS_DATE_TIME_EXTRA_INFO_LAST_DAY;
    // Meter is using UTC time zone.
    clock1.timeZone = 0;
    // Deviation is 60 minutes.
    clock1.deviation = 60;
    clock1.clockBase = DLMS_CLOCK_BASE_FREQUENCY_50;
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// This method adds example register object.
///////////////////////////////////////////////////////////////////////
int addRegisterObject(void)
{
  int ret;
  const unsigned char ln[6] = {1, 0, 1, 8, 0, 255};
  if ((ret = INIT_OBJECT(activePowerL1, DLMS_OBJECT_TYPE_REGISTER, ln)) == 0)
  {
    activePowerL1Value = 10;
    GX_FLOAT_BYREF(activePowerL1.value, MainData.em_data.total_power);
    // 10 ^ 3 =  1000
    activePowerL1.scaler = 0;
    activePowerL1.unit = 30;
  }
  return ret;
} 

///////////////////////////////////////////////////////////////////////
// This method adds example register object.
///////////////////////////////////////////////////////////////////////
int addT1positiveObject(void)
{
  int ret;
  const unsigned char ln[6] = {1, 0, 1, 8, 1, 255};
  if ((ret = INIT_OBJECT(T1positive, DLMS_OBJECT_TYPE_REGISTER, ln)) == 0)
  {
    GX_FLOAT_BYREF(T1positive.value, MainData.all_energy.T1_posi);
    // 10 ^ 3 =  1000
    T1positive.scaler = 0;
    T1positive.unit = 30;
  }
  return ret;
} 
///////////////////////////////////////////////////////////////////////
// This method adds example register object.
///////////////////////////////////////////////////////////////////////
int addT2positiveObject(void)
{
  int ret;
  const unsigned char ln[6] = {1, 0, 1, 8, 2, 255};
  if ((ret = INIT_OBJECT(T2positive, DLMS_OBJECT_TYPE_REGISTER, ln)) == 0)
  {
    GX_FLOAT_BYREF(T2positive.value, MainData.all_energy.T2_posi);
    // 10 ^ 3 =  1000
    T2positive.scaler = 0;
    T2positive.unit = 30;
  }
  return ret;
} 
///////////////////////////////////////////////////////////////////////
// This method adds example register object.
///////////////////////////////////////////////////////////////////////
int addT3positiveObject(void)
{
  int ret;
  const unsigned char ln[6] = {1, 0, 1, 8, 3, 255};
  if ((ret = INIT_OBJECT(T3positive, DLMS_OBJECT_TYPE_REGISTER, ln)) == 0)
  {
    GX_FLOAT_BYREF(T3positive.value, MainData.all_energy.T3_posi);
    // 10 ^ 3 =  1000
    T3positive.scaler = 0;
    T3positive.unit = 30;
  }
  return ret;
} 
///////////////////////////////////////////////////////////////////////
// This method adds example register object.
///////////////////////////////////////////////////////////////////////
int addT4positiveObject(void)
{
  int ret;
  const unsigned char ln[6] = {1, 0, 1, 8, 4, 255};
  if ((ret = INIT_OBJECT(T4positive, DLMS_OBJECT_TYPE_REGISTER, ln)) == 0)
  {
    GX_FLOAT_BYREF(T4positive.value, MainData.all_energy.T4_posi);
    // 10 ^ 3 =  1000
    T4positive.scaler = 0;
    T4positive.unit = 30;
  }
  return ret;
} 

///////////////////////////////////////////////////////////////////////
// Add script table object for meter reset. This will erase the EEPROM.
///////////////////////////////////////////////////////////////////////
int addscriptTableGlobalMeterReset(void)
{
  int ret;
  static gxScript SCRIPTS[1] = {0};
  const unsigned char ln[6] = {0, 0, 10, 0, 0, 255};
  if ((ret = INIT_OBJECT(scriptTableGlobalMeterReset, DLMS_OBJECT_TYPE_SCRIPT_TABLE, ln)) == 0)
  {
    SCRIPTS[0].id = 1;
    ARR_ATTACH(scriptTableGlobalMeterReset.scripts, SCRIPTS, 1);
  }
  return ret;
} 

/////////////////////////////////////////////////////////////////////
// Add script table object for disconnect control.
// Action 1 calls remote_disconnect #1 (close).
// Action 2 calls remote_connect #2(open).
///////////////////////////////////////////////////////////////////////
int addscriptTableDisconnectControl(void)
{
  int ret;
  static gxScript SCRIPTS[2] = {0};
  static gxScriptAction ACTIONS1[1] = {0};
  static gxScriptAction ACTIONS2[1] = {0};
  const unsigned char ln[6] = {0, 0, 10, 0, 106, 255};
  if ((ret = INIT_OBJECT(scriptTableDisconnectControl, DLMS_OBJECT_TYPE_SCRIPT_TABLE, ln)) == 0)
  {
    SCRIPTS[0].id = 1;
    SCRIPTS[1].id = 2;
    ARR_ATTACH(scriptTableDisconnectControl.scripts, SCRIPTS, 2);
    ARR_ATTACH(SCRIPTS[0].actions, ACTIONS1, 1);
    ACTIONS1[0].type = DLMS_SCRIPT_ACTION_TYPE_EXECUTE;
    ACTIONS1[0].target = BASE(disconnectControl);
    ACTIONS1[0].index = 1;
    var_init(&ACTIONS1[0].parameter);
    // Action data is Int8 zero.
    GX_INT8(ACTIONS1[0].parameter) = 0;

    ARR_ATTACH(SCRIPTS[1].actions, ACTIONS2, 1);
    ACTIONS2[0].type = DLMS_SCRIPT_ACTION_TYPE_EXECUTE;
    ACTIONS2[0].target = BASE(disconnectControl);
    ACTIONS2[0].index = 2;
    var_init(&ACTIONS2[0].parameter);
    // Action data is Int8 zero.
    GX_INT8(ACTIONS2[0].parameter) = 0;
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// Add script table object for test mode. In test mode meter is sending trace to the serial port.
///////////////////////////////////////////////////////////////////////
int addscriptTableActivatetestMode(void)
{
  int ret;
  static gxScript SCRIPTS[1] = {0};
  const unsigned char ln[6] = {0, 0, 10, 0, 101, 255};
  if ((ret = INIT_OBJECT(scriptTableActivatetestMode, DLMS_OBJECT_TYPE_SCRIPT_TABLE, ln)) == 0)
  {
    SCRIPTS[0].id = 1;
    ARR_ATTACH(scriptTableActivatetestMode.scripts, SCRIPTS, 1);
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// Add script table object for Normal mode. In normal mode meter is NOT sending trace to the serial port.
///////////////////////////////////////////////////////////////////////
int addscriptTableActivateNormalMode(void)
{
  int ret;
  static gxScript SCRIPTS[1];
  const unsigned char ln[6] = {0, 0, 10, 0, 102, 255};
  if ((ret = INIT_OBJECT(scriptTableActivateNormalMode, DLMS_OBJECT_TYPE_SCRIPT_TABLE, ln)) == 0)
  {
    SCRIPTS[0].id = 1;
    ARR_ATTACH(scriptTableActivateNormalMode.scripts, SCRIPTS, 1);
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// Add profile generic (historical data) object.
///////////////////////////////////////////////////////////////////////
int addLoadProfileProfileGeneric(void)
{
  int ret;
  // Two capture objects.
  static gxTarget CAPTURE_OBJECT[2] = {0};
  const unsigned char ln[6] = {1, 0, 99, 1, 0, 255};
  if ((ret = INIT_OBJECT(profileGeneric, DLMS_OBJECT_TYPE_PROFILE_GENERIC, ln)) == 0)
  {
    profileGeneric.capturePeriod = 60;
    // Maximum row count. One row takes 6 bytes. Allocate 150 rows = 900B.
    profileGeneric.profileEntries = 150;
    profileGeneric.sortMethod = DLMS_SORT_METHOD_FIFO;
    // entries in use.
    profileGeneric.entriesInUse = 0;
    ///////////////////////////////////////////////////////////////////
    // Add 2 columns.
    ARR_ATTACH(profileGeneric.captureObjects, CAPTURE_OBJECT, 2);
    // Add clock object.
    CAPTURE_OBJECT[0].target = BASE(clock1);
    CAPTURE_OBJECT[0].attributeIndex = 2;
    CAPTURE_OBJECT[0].dataIndex = 0;
    // Add active power.
    CAPTURE_OBJECT[1].target = BASE(activePowerL1);
    CAPTURE_OBJECT[1].attributeIndex = 2;
    CAPTURE_OBJECT[1].dataIndex = 0;
    // Set clock to sort object.
    profileGeneric.sortObject = BASE(clock1);
    profileGeneric.sortObjectAttributeIndex = 2;
  }
  return 0;
}

///////////////////////////////////////////////////////////////////////
// Add profile generic (historical data) object.
///////////////////////////////////////////////////////////////////////
int addEventLogProfileGeneric(void)
{
  int ret;
  // Two capture objects. Clock and event code
  static gxTarget CAPTURE_OBJECT[2] = {0};
  const unsigned char ln[6] = {1, 0, 99, 98, 0, 255};
  if ((ret = INIT_OBJECT(eventLog, DLMS_OBJECT_TYPE_PROFILE_GENERIC, ln)) == 0)
  {
    // events are not captured.
    eventLog.capturePeriod = 0;
    // Maximum row count. One row takes 6 bytes. Allocate 150 rows = 900B.
    eventLog.profileEntries = 150;
    eventLog.sortMethod = DLMS_SORT_METHOD_FIFO;
    // entries in use.
    eventLog.entriesInUse = 0;
    ///////////////////////////////////////////////////////////////////
    // Add 2 columns.
    ARR_ATTACH(eventLog.captureObjects, CAPTURE_OBJECT, 2);
    // Add clock object.
    CAPTURE_OBJECT[0].target = BASE(clock1);
    CAPTURE_OBJECT[0].attributeIndex = 2;
    CAPTURE_OBJECT[0].dataIndex = 0;
    // Add active power.
    CAPTURE_OBJECT[1].target = BASE(eventCode);
    CAPTURE_OBJECT[1].attributeIndex = 2;
    CAPTURE_OBJECT[1].dataIndex = 0;
    // Set clock to sort object.
    eventLog.sortObject = BASE(clock1);
    eventLog.sortObjectAttributeIndex = 2;
  }
  return 0;
}
///////////////////////////////////////////////////////////////////////
// Add action schedule object for disconnect control to close the led.
///////////////////////////////////////////////////////////////////////
int addActionScheduleDisconnectClose(void)
{
  int ret;
  const unsigned char ln[6] = {0, 0, 15, 0, 1, 255};
  static gxtime EXECUTION_TIMES[10];
  if ((ret = INIT_OBJECT(actionScheduleDisconnectClose, DLMS_OBJECT_TYPE_ACTION_SCHEDULE, ln)) == 0)
  {
    actionScheduleDisconnectClose.executedScript = &scriptTableDisconnectControl;
    actionScheduleDisconnectClose.executedScriptSelector = 1;
    actionScheduleDisconnectClose.type = DLMS_SINGLE_ACTION_SCHEDULE_TYPE1;
    ARR_ATTACH(actionScheduleDisconnectClose.executionTime, EXECUTION_TIMES, 0);
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// Add action schedule object for disconnect control to open the led.
///////////////////////////////////////////////////////////////////////
int addActionScheduleDisconnectOpen(void)
{
  int ret;
  const unsigned char ln[6] = {0, 0, 15, 0, 3, 255};
  static gxtime EXECUTION_TIMES[10];
  // Action schedule execution times.
  if ((ret = INIT_OBJECT(actionScheduleDisconnectOpen, DLMS_OBJECT_TYPE_ACTION_SCHEDULE, ln)) == 0)
  {
    actionScheduleDisconnectOpen.executedScript = &scriptTableDisconnectControl;
    actionScheduleDisconnectOpen.executedScriptSelector = 2;
    actionScheduleDisconnectOpen.type = DLMS_SINGLE_ACTION_SCHEDULE_TYPE1;
    ARR_ATTACH(actionScheduleDisconnectOpen.executionTime, EXECUTION_TIMES, 0);
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// Add Disconnect control object.
///////////////////////////////////////////////////////////////////////
int addDisconnectControl(void)
{
  int ret;
  const unsigned char ln[6] = {0, 0, 96, 3, 10, 255};
  if ((ret = INIT_OBJECT(disconnectControl, DLMS_OBJECT_TYPE_DISCONNECT_CONTROL, ln)) == 0)
  {
  }
  return ret;
}

///////////////////////////////////////////////////////////////////////
// Add IEC HDLC Setup object.
///////////////////////////////////////////////////////////////////////
int addIecHdlcSetup(void)
{
  int ret = 0;
  unsigned char ln[6] = {0, 0, 22, 0, 0, 255};
  if ((ret = INIT_OBJECT(hdlc, DLMS_OBJECT_TYPE_IEC_HDLC_SETUP, ln)) == 0)
  {
    hdlc.communicationSpeed = DLMS_BAUD_RATE_9600;
    hdlc.windowSizeReceive = hdlc.windowSizeTransmit = 1;
    hdlc.maximumInfoLengthTransmit = hdlc.maximumInfoLengthReceive = 128;
    hdlc.inactivityTimeout = 110;
    hdlc.deviceAddress = 0x00;
  }
  Server_setHdlc(&hdlc);
  return ret;
}

#ifdef USE_TIME_INTERRUPT

#ifndef ESP_PLATFORM
// Increase the time once per second.
ISR(TIMER1_COMPA_vect)
{
  ++clock1.time.value;
}
#else
hw_timer_t *timer = NULL;
void IRAM_ATTR onTime(void)
{
  ++clock1.time.value;
}
#endif // ESP_PLATFORM

/*
  Use interrupts to increase the time.
*/
void setTimer(void)
{
#ifndef ESP_PLATFORM
  // Stop interrupts.
  cli();
  // set timer1 interrupt at 1Hz
  TCCR1A = 0;
  TCCR1B = 0;
  // Initialize counter value to 0
  TCNT1 = 0;
  // set compare match register for 1hz increments
  OCR1A = 15624; // = (16*10^6) / (1*1024) - 1 (must be < 65536)
  // turn on CTC mode
  TCCR1B |= (1 << WGM12);
  // Set CS12 and CS10 bits for 1024 prescaler
  TCCR1B |= (1 << CS12) | (1 << CS10);
  // enable timer compare interrupt
  TIMSK1 |= (1 << OCIE1A);
  // Allow interrupts.
  sei();
#else
  timer = timerBegin(0, 80, true);
  timerAttachInterrupt(timer, &onTime, true);
  timerAlarmWrite(timer, 1000000, true);
  timerAlarmEnable(timer);
#endif // ESP_PLATFORM
}

#endif // USE_TIME_INTERRUPT

int Server_initObjects(gxObject **objects, unsigned short count)
{
  int ret;
  if (count == 0)
  {
    ret = DLMS_ERROR_CODE_INVALID_INVOKE_ID;
  }
  else
  {
    oa_attach(&settings.base.objects, objects, count);
    ret = oa_verify(&settings.base.objects);
  }
  return ret;
}

int Server_internalObjects(gxObject **objects, unsigned short count)
{
  oa_attach(&settings.base.internalObjects, objects, count);
  return 0;
}

// Initialize server.
int Server_initialize(void)
{
  return svr_initialize(&settings);
}

void Server_assingBlockCipherKey(dlmsVARIANT *value)
{
  GX_OCTET_STRING(*value, &settings.base.cipher.blockCipherKey, 16); 
}

void Server_assingAuthenticationKey(dlmsVARIANT *value)
{
  GX_OCTET_STRING(*value, &settings.base.cipher.authenticationKey, 16); 
}


void Server_assignServerInvocationCounter(dlmsVARIANT *value)
{
  GX_UINT32_BYREF(*value, settings.base.cipher.invocationCounter);
}



// Set HDLC setup. This is used for inactivity timeout.
void Server_setHdlc(gxIecHdlcSetup *hdlc)
{
  settings.hdlc = hdlc;
}
