/**
 * @file    mydlms.h
 * @author  Application Team
 * @version V5.0.0
 * @date    2022-10-19
 * @brief   Main program head.
 ******************************************************************************/

#ifndef __MYDLMS_H
#define __MYDLMS_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "target.h"
#include "v_stdio.h"
#include <stdio.h>
#include "GXDLMSServer.h"
#include "usart.h"

#define LED_BUILTIN 13
#define HIGH 0x1
#define LOW 0x0

#define SETTINGS_BUFFER_SIZE 2000
#define LOAD_PROFILE_BUFFER_SIZE 1000
#define EVENT_PROFILE_BUFFER_SIZE 1000

  int EEPROMread(uint32_t addr);
  int EEPROMwrite(uint32_t addr, unsigned char data);

  extern dlmsServerSettings settings;
	
	extern gxByteBuffer rx_reply;

extern gxClock clock1;
	
	
  //    /*Return EEPROM or Flash size.*/
  //    extern uint32_t SERIALIZER_SIZE(void);
  //    //Read bytes from.
  //    extern int SERIALIZER_LOAD(uint32_t index, uint32_t count, void* value);
  //    //Write byte
  //    extern int SERIALIZER_SAVE(uint32_t index, uint32_t count, const void* value);

  void mysever_init(void);

  DLMS_ACCESS_MODE getProfileGenericAttributeAccess(
      dlmsSettings *settings,
      gxObject *obj,
      unsigned char index);

  DLMS_ACCESS_MODE getPushSetupAttributeAccess(
      dlmsSettings *settings,
      unsigned char index);

  DLMS_ACCESS_MODE getDisconnectControlAttributeAccess(
      dlmsSettings *settings,
      unsigned char index);

  DLMS_ACCESS_MODE getActionSchduleAttributeAccess(
      dlmsSettings *settings,
      unsigned char index);

  DLMS_ACCESS_MODE getRegisterAttributeAccess(
      dlmsSettings *settings,
      unsigned char index);

  DLMS_ACCESS_MODE getDataAttributeAccess(
      dlmsSettings *settings,
      unsigned char index);

  DLMS_ACCESS_MODE getScriptTableAttributeAccess(
      dlmsSettings *settings,
      unsigned char index);

  DLMS_ACCESS_MODE getHdlcSetupAttributeAccess(
      dlmsSettings *settings,
      unsigned char index);

  DLMS_ACCESS_MODE getAssociationAttributeAccess(
      dlmsSettings *settings,
      unsigned char index);

  int readProfileGeneric(
      dlmsSettings *settings,
      gxProfileGeneric *pg,
      unsigned char type,
      gxValueEventArg *e);

  int getProfileGenericDataByRangeFromRingBuffer(
      dlmsSettings *settings,
      unsigned char type,
      gxValueEventArg *e);

  int svr_findObject(
      dlmsSettings *settings,
      DLMS_OBJECT_TYPE objectType,
      int sn,
      unsigned char *ln,
      gxValueEventArg *e);

  DLMS_SOURCE_DIAGNOSTIC svr_validateAuthentication(
      dlmsServerSettings *settings,
      DLMS_AUTHENTICATION authentication,
      gxByteBuffer *password);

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
      unsigned short pduBufferSize);

  int addAssociationNone(void);
  int addAssociationLow(void);
  int addAssociationHigh(void);
  int addAssociationHighGMac(void);
  int addSecuritySetupLow(void);
  int addSecuritySetupHigh(void);
  int addLogicalDeviceName(void);
  int addEeprom(void);
  int addEventCode(void);
  int addUnixTime(void);
  int addInvocationCounter(void);
  int addTestMode(void);
  int addBlockCipherKey(void);
  int addAuthenticationKey(void);
  int addKek(void);
  int addServerInvocationCounter(void);
  int addPushSetup(void);
  int addClockObject(void);
  int addRegisterObject(void);
  int addscriptTableGlobalMeterReset(void);
  int addscriptTableDisconnectControl(void);
  int addscriptTableActivatetestMode(void);
  int addscriptTableActivateNormalMode(void);
  int addLoadProfileProfileGeneric(void);
  int addEventLogProfileGeneric(void);
  int addActionScheduleDisconnectClose(void);
  int addActionScheduleDisconnectClose(void);
  int addDisconnectControl(void);
  int addIecHdlcSetup(void);
  void setTimer(void);
  int addActionScheduleDisconnectOpen(void);
		int addT1positiveObject(void);
	int addT2positiveObject(void);
	int addT3positiveObject(void);
	int addT4positiveObject(void);	
	
	int addMeterSerialNumber(void);	
	int addVoltage(void);
	int addPhaseCurrent(void);
	int addNeutralCurrent(void);
	int addPowerFactor(void);
	int addFrequency(void);
	int addPower(void);
	int addT1_posi(void);
	int addT2_posi(void);
	int addT3_posi(void);
	int addB1_posi(void);
	int addB2_posi(void);
	int addB3_posi(void);
	int addB4_posi(void);
	int addB5_posi(void);
	int addB6_posi(void);
	int addCum_MD(void);
	int addactivityCalendarActiveTime(void);
	
	int addTarifficationScriptTable(void);
	int addRegisterActivation(void);
	int addActivityCalendar(void);
	int addSpecialDaysTable(void);			
	int addCurrentlyActiveTariff(void);		
	int addLimiter(void);					
	
  uint32_t SERIALIZER_SIZE(void);
  int SERIALIZER_LOAD(uint32_t index, uint32_t count, void *value);
  int SERIALIZER_SAVE(uint32_t index, uint32_t count, const void *value);

  void GXTRACE(const char *str, const char *data);
  void GXTRACE_INT(const char *str, int32_t value);
  void GXTRACE_LN(const char *str, uint16_t type, unsigned char *ln);
  int saveSettings(gxObject *savedObject, uint16_t savedAttributes);
  int loadSettings(void);
  uint32_t time_current(void);
  void handleEventLogActions(gxValueEventArg *it);
  uint16_t readEventCode(void);
  void captureEventLog(uint16_t value);
  void handleLoadProfileActions(gxValueEventArg *it);
  uint16_t readActivePowerValue(void);
  void updateState(uint16_t value);
	
#ifndef DLMS_IGNORE_PUSH_SETUP	
  int generatePushSetupMessages(gxPushSetup *push, message *messages);
  int sendPush(dlmsSettings *settings, gxPushSetup *push);
#endif //DLMS_IGNORE_PUSH_SETUP

  void svr_preGet(dlmsSettings *settings, gxValueEventCollection *args);
  void svr_preWrite(dlmsSettings *settings, gxValueEventCollection *args);
  void svr_preRead(dlmsSettings *settings, gxValueEventCollection *args);
  void time_now(gxtime *value, unsigned char meterTime);
  int getRestrictingObject(dlmsSettings *settings, gxValueEventArg *e, gxObject **obj, short *index);
  int32_t getCommunicationSpeed(void);
  int svr_invalidConnection(dlmsServerSettings *settings);
  void createObjects(void);

  void DLMS_init(void);
  void DLMS_sever_program(void);
	int dlms_checkRX(dlms_rx_t *  rx);

  int Server_initObjects(gxObject **objects, unsigned short count);
  int Server_internalObjects(gxObject **objects, unsigned short count);
  int Server_initialize(void);
  void Server_assingBlockCipherKey(dlmsVARIANT *value);
  void Server_assingAuthenticationKey(dlmsVARIANT *value);
  void Server_assignServerInvocationCounter(dlmsVARIANT *value);
  void Server_setHdlc(gxIecHdlcSetup *hdlc);


void Server_assingMeterSerialNumber(dlmsVARIANT *value);

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/*********************************** END OF FILE ******************************/
