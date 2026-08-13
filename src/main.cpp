// Include necessary libraries
#include <TFT_eSPI.h> // Hardware-specific library
#include <TJpg_Decoder.h> // JPEG decoding library
#include <time.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <SPI.h>
#include <SD.h>
#include <vector>

using namespace std;

#define SD_CS 15

//Connect to Wi-Fi network
const char* ssid = "Click for Virus";
const char* password = "D@LanQiul3rs";

// Create a TFT display object
TFT_eSPI tft = TFT_eSPI();

//Grab data from the APIs
String BaseUrl = "https://www.thesportsdb.com/api/v1/json/123/eventsday.php?d=";
String endpoint = BaseUrl; // Initialize endpoint with the base URL

//variables
time_t currentTime;
struct tm currentTimeInfo;
char ReadableCurrentTime[50];


unsigned long startMillis = 0;
unsigned long currentMillis = 0;
unsigned long starThirtySecTimer = 0;
unsigned long currenThirtySecTimer = 0;
unsigned long thirtySecDelay= 30000;
unsigned long hourDelay = 3600000; // Delay between API calls (360000 seconds/ 1 hour)

String scheduleData[10]; // Array to hold the schedule data
int displayedEvent = 0;


char output[50];

//---------Structures-------------//
struct scheduleInformation
{
  String event;
  String time;
  String league;
  String imageUrl;
  String img;
};

vector<scheduleInformation> schedInfo;


//Functions
void getScheduleData();
String formatScheduleTime(String &timeStr);
void displayItem(int eventNumber);
void displayNewItem(int eventNumber);
void displayText(String value);
bool tft_output(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t *bitmap);
void displayJPEG(const char *filename);
void downloadImage(String url, const char *filename);
void syncTime();

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println(F("\n\nTesting ILI9341 Display and SD Card..."));

  // --- 1. Initialize the Display ---
  tft.init();
  TJpgDec.setJpgScale(4);          // 1 = full size
  TJpgDec.setSwapBytes(true);      // Required for TFT_eSPI
  TJpgDec.setCallback(tft_output);
  tft.setRotation(1); // Adjust rotation as needed
  tft.invertDisplay(true); // Swap bytes for correct color representation
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_GOLD);
  tft.setTextSize(2);
  tft.setCursor(0, 0);
  tft.println("Hello World!");
  tft.println("Display OK.");

  

  
  Serial.println("Display initialized.");

  // --- Initialize SD Card ---
  pinMode(SD_CS, OUTPUT);
  digitalWrite(SD_CS, HIGH);

  if (!SD.begin(SD_CS))
  {
    Serial.println("error!");
    return;
  }
  Serial.println("it works");
  // ----- Read test.txt from SD card -----
File file = SD.open("/test/testfile.txt");

if (!file) {
  Serial.println("Failed to open test.txt");
} else {
  Serial.println("Contents of test.txt:");

  while (file.available()) {
    Serial.write(file.read());
  }

  file.close();
  Serial.println("\nDone reading file.");
  }

  displayJPEG("/test/test.jpg"); // Display the JPEG image from SD card
  

  // --- 2. Connect to Wi-Fi ---
  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("Connected to Wi-Fi");



  // --- 3. Get the current time ---

    // Configure time using NTP
  configTzTime("CST-8",  "pool.ntp.org", "time.nist.gov");

  
  Serial.println("Waiting for time synchronization...");

  

  struct tm t;

  while (!getLocalTime(&t))
  {
    /* code */
    Serial.println("waiting...");
    delay(1000);
  }
  
  Serial.println("Time synchronized.");


  strftime(output, 50, "%Y-%m-%d", &t);
  Serial.print("Current date: ");
  Serial.println(output);

  // Download image
  String imageURL =
    "https://www.thesportsdb.com/images/media/event/thumb/g1wdfv1784759802.jpg";

  downloadImage(imageURL, "/event.jpg");

  // Display image
  displayJPEG("/event.jpg");

  SD.remove("/event.jpg"); // Remove the image file after displaying it

  // tft.println(t.tm_hour);

  tft.println("Current date: ");
  tft.println(output);

  tft.fillScreen(TFT_BLACK);

  startMillis = millis(); // Store the start time for the timer
  getScheduleData(); // Call the function to fetch schedule data
  displayNewItem(displayedEvent);
  starThirtySecTimer = millis();

}

void loop() {

  currentMillis = millis(); // Get the current time
  currenThirtySecTimer = millis();

  //Check the time once every hour
  if (currentMillis - startMillis >= hourDelay) {

    // Restart the timer
    startMillis = currentMillis; // Reset the timer

    //Getting the time
    currentTime = time(NULL);
    localtime_r(&currentTime, &currentTimeInfo);

    if (currentTimeInfo.tm_hour == 1)
    {
      for (int i = 0; i < schedInfo.size(); i++)
      {
        SD.remove(schedInfo.at(i).img.c_str()); // Remove the image file from SD card
      }
      schedInfo.clear(); // Clear the vector
      getScheduleData();
    }
    
  } 

  if (currenThirtySecTimer - starThirtySecTimer >= thirtySecDelay)
  {
    starThirtySecTimer = currenThirtySecTimer; //restart timer

    if (displayedEvent >= schedInfo.size() - 1)
    {
      displayedEvent = 0;
    }
    else{
      displayedEvent++;
    }
    displayNewItem(displayedEvent);
    
  }
  

}

void displayItem(int eventNumber){
  // Clear screen
  tft.fillScreen(TFT_BLACK);


  // Time
  tft.setTextSize(2);
  tft.setCursor(0, 20);
  tft.println(schedInfo.at(eventNumber).time);


  // League name
  tft.setTextSize(3);
  tft.setCursor(0, 70);
  tft.println(schedInfo.at(eventNumber).league);


  // Event name
  tft.setTextSize(2);
  tft.setCursor(0, 150);
  tft.println(schedInfo.at(eventNumber).event);

}

void displayNewItem(int eventNumber){
  // Clear screen
  tft.fillScreen(TFT_BLACK);

  displayJPEG(schedInfo.at(eventNumber).img.c_str()); // Display the downloaded image


  // // Time
  // tft.setTextSize(2);
  // tft.setCursor(0, 20);
  // tft.println(schedInfo.at(eventNumber).time);


  // // League name
  // tft.setTextSize(3);
  // tft.setCursor(0, 70);
  // tft.println(schedInfo.at(eventNumber).league);


  // // Event name
  // tft.setTextSize(2);
  // tft.setCursor(0, 150);
  // tft.println(schedInfo.at(eventNumber).event);

}

void getScheduleData() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http; // Create an HTTPClient object

    endpoint = BaseUrl + output; // Append the current date to the endpoint
    Serial.print("Requesting URL: ");
    Serial.println(endpoint);

    http.begin(endpoint); // Specify the URL
    int httpResponseCode = http.GET(); // Make the GET request

    // Check the response code
    if (httpResponseCode > 0) {

      // Read data as JSON
      String jsonData = http.getString();
      Serial.println(jsonData);

      // Parse the JSON data
      JsonDocument doc;
      deserializeJson(doc, jsonData);
      JsonArray events = doc["events"].as<JsonArray>();

      //variable to store all the data
      struct scheduleInformation si[events.size()];
      struct scheduleInformation temp;

      // Extract the schedule data
      for (size_t i = 0; i < events.size(); i++) {
        JsonObject event = events[i];

        temp.event = event["strEvent"].as<String>();
        temp.league = event["strLeague"].as<String>();
        String eventTimeStr = event["strTimestamp"].as<String>();
        temp.time = formatScheduleTime(eventTimeStr);
        temp.imageUrl = event["strThumb"].as<String>();

        // Download the image and save it to SD card
        String imageFilename = "/event_" + String(i) + ".jpg";
        downloadImage(temp.imageUrl, imageFilename.c_str());

        temp.img = imageFilename;

        schedInfo.push_back(temp);
      }

      for (size_t i = 0; i < events.size(); i++) {
        //Serial.println(scheduleData[i]);
        Serial.println(schedInfo.at(i).event);
      }
      //displaySchedule(); // Display the schedule on the TFT screen

    } else {
      Serial.print("Error on HTTP request: ");
      Serial.println(httpResponseCode);
    }

    http.end(); // Free resources
  }
}

String formatScheduleTime(String &timeStr){
  
  struct tm event = {};

  sscanf(timeStr.c_str(), 
    "%d-%d-%dT%d:%d:%d", 
    &event.tm_year, 
    &event.tm_mon, 
    &event.tm_mday, 
    &event.tm_hour, 
    &event.tm_min, 
    &event.tm_sec);

  event.tm_year -= 1900; // Adjust year
  event.tm_mon -= 1;     // Adjust month

  //save current time to eventTime and convert to local time

  // Store current timezone
  char oldTZ[50];

  if (getenv("TZ") != nullptr) {
    strcpy(oldTZ, getenv("TZ"));
  }

  //Temporarily set timezone to UTC for conversion
  setenv("TZ", "UTC0", 1); // Set timezone to UTC for conversion
  tzset(); // Apply the timezone change

  time_t eventTime = mktime(&event); // Convert to time_t

  // Restore the original timezone
  setenv("TZ", oldTZ, 1); // Restore original timezone
  tzset(); // Apply the timezone change

  struct tm local;

  localtime_r(&eventTime, &local); // Convert to local time

  // Format the time as "HH:MM"
  char buffer[6];
  strftime(buffer, sizeof(buffer), "%H:%M", &local);

  return String(buffer);
}

bool tft_output(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t *bitmap)
{
    // Stop drawing if the image goes off the screen
    if (y >= tft.height()) return 0;

    tft.pushImage(x, y, w, h, bitmap);
    return 1;
}

void displayJPEG(const char *filename)
{
    File jpegFile = SD.open(filename, FILE_READ);

    if (!jpegFile)
    {
        Serial.println("Failed to open JPEG!");
        return;
    }

    Serial.print("File size: ");
    Serial.println(jpegFile.size());

    jpegFile.close();

    Serial.println("Drawing JPEG...");

    uint16_t rc = TJpgDec.drawSdJpg(0, 0, filename);

    if (rc == 0)
    {
        Serial.println("JPEG displayed!");
    }
    else
    {
        Serial.print("JPEG draw failed. Error code: ");
        Serial.println(rc);
    }
}

void downloadImage(String url, const char *filename)
{
    HTTPClient http;

    Serial.println("Downloading image:");
    Serial.println(url);

    http.begin(url);

    int httpCode = http.GET();

    if (httpCode != HTTP_CODE_OK)
    {
        Serial.print("Image download failed: ");
        Serial.println(httpCode);

        http.end();
        return;
    }

    File file = SD.open(filename, FILE_WRITE);

    if (!file)
    {
        Serial.println("Could not open file for writing!");
        http.end();
        return;
    }

    WiFiClient *stream = http.getStreamPtr();

    uint8_t buffer[1024];

    int remaining = http.getSize();

    while (http.connected() && (remaining > 0 || remaining == -1))
    {
        size_t available = stream->available();

        if (available)
        {
            int bytesToRead = available;

            if (bytesToRead > sizeof(buffer))
                bytesToRead = sizeof(buffer);

            int bytesRead = stream->readBytes(buffer, bytesToRead);

            file.write(buffer, bytesRead);

            if (remaining > 0)
                remaining -= bytesRead;
        }

        delay(1);
    }

    file.close();
    http.end();

    Serial.println("Image downloaded!");
}