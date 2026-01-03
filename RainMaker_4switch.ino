/*************************************************************************************************************************************************************************************
 * This example demonstrates the ESP RainMaker with a standard Four Switch device's.
 * YouTube Video           :- https://youtube.com/@diytechknowledge.?feature=shared
 * Telegram Channel        :- https://t.me/DIYTechKnowledge
 * WhatsApp Channel        :- https://whatsapp.com/channel/0029Va534jyJUM2gfHlrNr3z
 * ESP32 Board version     :- 2.0.0 or above                            
 * Select Board            :- ESP32 Dev Module 
 * Select Partition Scheme :- RainMaker 
 * Not required any library                  *********DIY Tech Knowledge***********
*************************************************************************************************************************************************************************/

#include "RMaker.h"
#include "WiFi.h"
#include "WiFiProv.h"
#include "AppInsights.h"
#include "esp_sntp.h"

#define DEFAULT_POWER_MODE false
const char *service_name = "PROV_1234";
const char *pop = "abcd1234";

// define the Device Name 
char device_1[] = "Bulb";
char device_2[] = "Night bulb";
char device_3[] = "TV";
char device_4[] = "Fan";

// define the GPIO for WiFi status and Boot button
static int WiFistatus = 2;
static int boot       = 0;
// define the GPIO connected with Relays
static int relay_1 = 21;
static int relay_2 = 22;
static int relay_3 = 23;
static int relay_4 = 25;
// define the GPIO connected with Switches 
static int switch_1 = 12;
static int switch_2 = 13;
static int switch_3 = 14;
static int switch_4 = 15;

// Variable for reading pin status
//Relay State
bool relay_state_1 = false;
bool relay_state_2 = false;
bool relay_state_3 = false;
bool relay_state_4 = false;
//Switch State
bool switch_state_1 = false;
bool switch_state_2 = false;
bool switch_state_3 = false;
bool switch_state_4 = false;


// The framework provides some standard device types like switch, lightbulb,fan, temperaturesensor.

static Switch my_switch_1 (device_1, &relay_1);
static Switch my_switch_2 (device_2, &relay_2);
static Switch my_switch_3 (device_3, &relay_3);
static Switch my_switch_4 (device_4, &relay_4);


void sysProvEvent(arduino_event_t *sys_event)
{
    switch (sys_event->event_id) {
    case ARDUINO_EVENT_PROV_START:
#if CONFIG_IDF_TARGET_ESP32S2
        Serial.printf("\nProvisioning Started with name \"%s\" and PoP \"%s\" on SoftAP\n", service_name, pop);
        printQR(service_name, pop, "softap");
#else
        Serial.printf("\nProvisioning Started with name \"%s\" and PoP \"%s\" on BLE\n",service_name, pop);
        printQR(service_name, pop, "ble");
#endif
        break;
    case ARDUINO_EVENT_PROV_INIT:
        wifi_prov_mgr_disable_auto_stop(10000);
        break;
    case ARDUINO_EVENT_PROV_CRED_SUCCESS:
        wifi_prov_mgr_stop_provisioning();
        break;
    case ARDUINO_EVENT_WIFI_STA_CONNECTED:
         Serial.printf("\nConnected to Wi-Fi\n");
         digitalWrite(WiFistatus, true);
         break;
         default:;
    }
}

void write_callback(Device *device, Param *param, const param_val_t val,void *priv_data, write_ctx_t *ctx)
{
    const char *device_name = device->getDeviceName();
    const char *param_name = param->getParamName();
    
   if (strcmp(device_name, device_1) == 0) {

       Serial.printf("Bulb 💡 = %s\n", val.val.b? "true" : "false");

    if (strcmp(param_name, "Power") == 0) {
        Serial.printf("Received value = %s for %s - %s\n", val.val.b ? "true" : "false", device_name, param_name);
        relay_state_1 = val.val.b;
        (relay_state_1 == false) ? digitalWrite(relay_1, false) : digitalWrite(relay_1, true);
        param->updateAndReport(val);
    }
  }else if (strcmp(device_name, device_2) == 0) {

       Serial.printf("Night Bulb💡 = %s\n", val.val.b? "true" : "false");

    if (strcmp(param_name, "Power") == 0) {
        Serial.printf("Received value = %s for %s - %s\n", val.val.b ? "true" : "false", device_name, param_name);
        relay_state_2 = val.val.b;
        (relay_state_2 == false) ? digitalWrite(relay_2, false) : digitalWrite(relay_2, true);
        param->updateAndReport(val);
    }
  }else if (strcmp(device_name, device_3) == 0) {

       Serial.printf("TV 📺 = %s\n", val.val.b? "true" : "false");

    if (strcmp(param_name, "Power") == 0) {
        Serial.printf("Received value = %s for %s - %s\n", val.val.b ? "true" : "false", device_name, param_name);
        relay_state_3 = val.val.b;
        (relay_state_3 == false) ? digitalWrite(relay_3, false) : digitalWrite(relay_3, true);
        param->updateAndReport(val);
    }
  }else if(strcmp(device_name, device_4) == 0) {

       Serial.printf("Fan = %s\n", val.val.b? "true" : "false");

    if (strcmp(param_name, "Power") == 0) {
        Serial.printf("Received value = %s for %s - %s\n", val.val.b ? "true" : "false", device_name, param_name);
        relay_state_4 = val.val.b;
        (relay_state_4 == false) ? digitalWrite(relay_4, false) : digitalWrite(relay_4, true);
        param->updateAndReport(val);
    }
  }
}

void manual_control()
{
  if (digitalRead(switch_1) == false && switch_state_1 == false)
   {
    relay_state_1 = false;
    switch_state_1 = false;
    Serial.printf("Switch-1 State to %s.\n", switch_state_1 ? "true" : "false");
    Serial.printf("Relay-1 State to %s.\n", relay_state_1 ? "true" : "false");
    my_switch_1.updateAndReportParam(ESP_RMAKER_DEF_POWER_NAME, relay_state_1);
    (switch_state_1 == false) ? digitalWrite(relay_1, false) : digitalWrite(relay_1, true);

  }else if (digitalRead(switch_1) == true && switch_state_1 == true)
   {
    relay_state_1 = true;
    switch_state_1 = true;
    Serial.printf("Switch-1 State to %s.\n", switch_state_1 ? "true" : "false");
    Serial.printf("Relay-1 State to %s.\n", relay_state_1 ? "true" : "false");
    my_switch_1.updateAndReportParam(ESP_RMAKER_DEF_POWER_NAME, relay_state_1);
    (switch_state_1 == true) ? digitalWrite(relay_1, false) : digitalWrite(relay_1, true);

  } 
}

void setup()
{
    Serial.begin(115200);
    pinMode(switch_1, INPUT);
    pinMode(switch_2, INPUT);
    pinMode(switch_3, INPUT);
    pinMode(switch_4, INPUT);
    pinMode(boot, INPUT);

    pinMode(relay_1, OUTPUT);
    pinMode(relay_2, OUTPUT);
    pinMode(relay_3, OUTPUT);
    pinMode(relay_4, OUTPUT);
    pinMode(WiFistatus, OUTPUT);

    digitalWrite(relay_1, DEFAULT_POWER_MODE);
    digitalWrite(relay_2, DEFAULT_POWER_MODE);
    digitalWrite(relay_3, DEFAULT_POWER_MODE);
    digitalWrite(relay_4, DEFAULT_POWER_MODE);
    digitalWrite(WiFistatus, DEFAULT_POWER_MODE);

    Node my_node;
    my_node = RMaker.initNode("ESP RainMaker Node");

    // Standard switch device
    my_switch_1.addCb(write_callback);
    my_switch_2.addCb(write_callback); 
    my_switch_3.addCb(write_callback);
    my_switch_4.addCb(write_callback);
    // Add switch device to the node
    my_node.addDevice(my_switch_1);
    my_node.addDevice(my_switch_2);
    my_node.addDevice(my_switch_3);
    my_node.addDevice(my_switch_4);

    // This is optional
    RMaker.enableOTA(OTA_USING_TOPICS);
    // If you want to enable scheduling, set time zone for your region using setTimeZone(). 
    //The list of available values are provided here https://rainmaker.espressif.com/docs/time-service.html
     RMaker.setTimeZone("Asia/India");
    //  Alternatively, enable the Timezone service and let the phone apps set the
    //  appropriate timezone
    RMaker.enableTZService();

    RMaker.enableSchedule();

    RMaker.enableScenes();
    // Enable ESP Insights. Insteads of using the default http transport, this function will
    // reuse the existing MQTT connection of Rainmaker, thereby saving memory space.
    initAppInsights();

    RMaker.enableSystemService(SYSTEM_SERV_FLAGS_ALL, 2, 2, 2);

    RMaker.start();

    WiFi.onEvent(sysProvEvent);
#if CONFIG_IDF_TARGET_ESP32S2
    WiFiProv.beginProvision(WIFI_PROV_SCHEME_SOFTAP, WIFI_PROV_SCHEME_HANDLER_NONE, WIFI_PROV_SECURITY_1, pop, service_name);
#else
    WiFiProv.beginProvision(WIFI_PROV_SCHEME_BLE, WIFI_PROV_SCHEME_HANDLER_FREE_BTDM,WIFI_PROV_SECURITY_1, pop, service_name);
#endif
    
}

void loop()
{
    if (digitalRead(boot) == false) // Push button pressed
    {  
        // Key debounce handling
        delay(100);
        int startTime = millis();
        while (digitalRead(boot) == false) {
            delay(50);
        }
        int endTime = millis();

        if ((endTime - startTime) > 10000) {
            // If key pressed for more than 10secs, reset all
            Serial.printf("Reset to factory.\n");
            RMakerFactoryReset(2);
        } else if ((endTime - startTime) > 3000) {
            Serial.printf("Reset Wi-Fi.\n");
            // If key pressed for more than 3secs, but less than 10,  Wi-Fi
            RMakerWiFiReset(2);
        } else {
          Serial.printf("Boot Button Pressed");
        }
        manual_control();
    }
    
    delay(100);
}
