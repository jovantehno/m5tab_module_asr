/**
 * M5Tab5 + Module ASR (CI1302) Test Application
 *
 * Pin connections via M5-Bus:
 *   Tab5 G37 (TXD0) -> Module ASR RX
 *   Tab5 G38 (RXD0) <- Module ASR TX
 *
 * Protocol: AA 55 [CMD_ID] 55 AA (115200 baud)
 */

#include <M5Unified.h>

// UART pins for Module ASR on M5-Bus
#define ASR_TX_PIN 37  // Tab5 TX -> Module RX
#define ASR_RX_PIN 38  // Tab5 RX <- Module TX
#define ASR_BAUD   115200

// Command IDs (from CI1302 default firmware)
#define CMD_WAKE_WORD     0xFF  // "Hi M Five" wake word
#define CMD_TURN_ON       0x14
#define CMD_TURN_OFF      0x15
#define CMD_INCREASE      0x17
#define CMD_DECREASE      0x18
#define CMD_PLAY_MUSIC    0x19
#define CMD_PAUSE         0x1A
#define CMD_NEXT_SONG     0x1B
#define CMD_PREVIOUS_SONG 0x1C

// Display state
static int lastCommandID = -1;
static unsigned long lastCommandTime = 0;
static int commandCount = 0;

// Send command to Module ASR
void sendCommand(uint8_t cmdID) {
    uint8_t packet[] = {0xAA, 0x55, cmdID, 0x55, 0xAA};
    Serial1.write(packet, 5);
    M5.Log.printf("TX: AA 55 %02X 55 AA\n", cmdID);
}

// Send wake-up command
void sendWakeup() {
    sendCommand(0xFF);
    M5.Display.fillRect(0, 200, 320, 40, TFT_BLUE);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLUE);
    M5.Display.drawCentreString("Sent Wake Command", 160, 210, 2);
}

// Get command name from ID
const char* getCommandName(uint8_t cmdID) {
    switch (cmdID) {
        case CMD_WAKE_WORD:     return "Hi M Five (Wake)";
        case CMD_TURN_ON:       return "Turn On";
        case CMD_TURN_OFF:      return "Turn Off";
        case CMD_INCREASE:      return "Increase";
        case CMD_DECREASE:      return "Decrease";
        case CMD_PLAY_MUSIC:    return "Play Music";
        case CMD_PAUSE:         return "Pause";
        case CMD_NEXT_SONG:     return "Next Song";
        case CMD_PREVIOUS_SONG: return "Previous Song";
        default:                return "Unknown";
    }
}

// Process received packet
void processPacket(uint8_t* data, size_t len) {
    // Log raw data
    M5.Log.print("RX: ");
    for (size_t i = 0; i < len; i++) {
        M5.Log.printf("%02X ", data[i]);
    }
    M5.Log.println();

    // Validate packet format: AA 55 [ID] 55 AA
    if (len >= 5 &&
        data[0] == 0xAA && data[1] == 0x55 &&
        data[3] == 0x55 && data[4] == 0xAA) {

        uint8_t cmdID = data[2];
        lastCommandID = cmdID;
        lastCommandTime = millis();
        commandCount++;

        // Update display
        M5.Display.fillRect(0, 80, 320, 100, TFT_BLACK);
        M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
        M5.Display.drawCentreString("Voice Command Received!", 160, 85, 2);

        M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
        char cmdStr[32];
        snprintf(cmdStr, sizeof(cmdStr), "ID: 0x%02X (%d)", cmdID, cmdID);
        M5.Display.drawCentreString(cmdStr, 160, 115, 4);

        M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
        M5.Display.drawCentreString(getCommandName(cmdID), 160, 155, 2);

        // Count
        char countStr[32];
        snprintf(countStr, sizeof(countStr), "Commands: %d", commandCount);
        M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
        M5.Display.drawCentreString(countStr, 160, 180, 2);
    }
}

// Draw UI
void drawUI() {
    M5.Display.fillScreen(TFT_BLACK);

    // Title
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.drawCentreString("M5Tab5 + ASR CI1302", 160, 10, 4);

    // Status
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.drawCentreString("Listening for voice commands...", 160, 50, 2);
    M5.Display.drawCentreString("Say 'Hi M Five' to wake", 160, 70, 1);

    // Command area (will be updated)
    M5.Display.drawRect(10, 78, 300, 115, TFT_DARKGREY);

    // Buttons
    M5.Display.fillRect(0, 200, 106, 40, TFT_BLUE);
    M5.Display.fillRect(107, 200, 106, 40, TFT_DARKGREEN);
    M5.Display.fillRect(214, 200, 106, 40, TFT_MAROON);

    M5.Display.setTextColor(TFT_WHITE);
    M5.Display.drawCentreString("Wake", 53, 210, 2);
    M5.Display.drawCentreString("Query", 160, 210, 2);
    M5.Display.drawCentreString("Clear", 267, 210, 2);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);

    M5.Display.setRotation(1);  // Landscape
    M5.Display.setBrightness(128);

    // Initialize UART for Module ASR
    Serial1.begin(ASR_BAUD, SERIAL_8N1, ASR_RX_PIN, ASR_TX_PIN);

    M5.Log.println("=== M5Tab5 + Module ASR (CI1302) Test ===");
    M5.Log.printf("UART: TX=G%d, RX=G%d @ %d baud\n", ASR_TX_PIN, ASR_RX_PIN, ASR_BAUD);

    drawUI();

    // Send initial wake to check connection
    delay(500);
    sendWakeup();
}

void loop() {
    M5.update();

    // Handle touch buttons
    if (M5.Touch.getCount() > 0) {
        auto t = M5.Touch.getDetail();
        if (t.wasPressed()) {
            if (t.y > 200) {  // Button area
                if (t.x < 106) {
                    // Wake button
                    sendWakeup();
                } else if (t.x < 214) {
                    // Query button
                    sendCommand(0x00);
                    M5.Display.fillRect(0, 200, 320, 40, TFT_DARKGREEN);
                    M5.Display.setTextColor(TFT_WHITE);
                    M5.Display.drawCentreString("Sent Query", 160, 210, 2);
                } else {
                    // Clear button
                    drawUI();
                    commandCount = 0;
                }
            }
        }
    }

    // Read data from Module ASR
    static uint8_t rxBuffer[16];
    static size_t rxIndex = 0;

    while (Serial1.available()) {
        uint8_t b = Serial1.read();

        // Look for start of packet (AA 55)
        if (rxIndex == 0 && b != 0xAA) continue;
        if (rxIndex == 1 && b != 0x55) { rxIndex = 0; continue; }

        rxBuffer[rxIndex++] = b;

        // Complete packet received (5 bytes)
        if (rxIndex >= 5) {
            processPacket(rxBuffer, rxIndex);
            rxIndex = 0;
        }
    }

    // Clear old command display after 3 seconds
    if (lastCommandID >= 0 && millis() - lastCommandTime > 3000) {
        M5.Display.fillRect(11, 79, 298, 113, TFT_BLACK);
        M5.Display.setTextColor(TFT_DARKGREY, TFT_BLACK);
        M5.Display.drawCentreString("Waiting...", 160, 130, 2);
        lastCommandID = -1;

        // Restore buttons
        M5.Display.fillRect(0, 200, 106, 40, TFT_BLUE);
        M5.Display.fillRect(107, 200, 106, 40, TFT_DARKGREEN);
        M5.Display.fillRect(214, 200, 106, 40, TFT_MAROON);
        M5.Display.setTextColor(TFT_WHITE);
        M5.Display.drawCentreString("Wake", 53, 210, 2);
        M5.Display.drawCentreString("Query", 160, 210, 2);
        M5.Display.drawCentreString("Clear", 267, 210, 2);
    }

    delay(10);
}
