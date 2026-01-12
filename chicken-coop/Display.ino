/*
  nokia 5510 display
  https://gist.github.com/kotfarepra/2a7e009de3e640b4ea45
*/

//usage
//Init the LCD
//LCDInit();
//LCDClear();
//gotoXY(0, 2);
//LCDString("Chicken Coop ");

#if defined (__LCD_INSTALLED__)
/*
  #define PIN_SCE   D6//12 //pin GPIO12 ON ESP , pin SCE ON LCD
  #define PIN_RESET D4//2 //pin GPI02 on ESP , pin RST on LCD
  #define PIN_DC    D5//14 //pin GPIO14 on ESP , pin DC on LCD
  #define PIN_SDIN  D2//4 //pin GPIO4 on ESP , pin SDIN on LCD
  #define PIN_SCLK  D1//5 //pin GPIO5 on ESP  , pin SLCK on LCD
*/
#define PIN_SCE   D1 //pin GPIO5 ON ESP , pin SCE ON LCD
#define PIN_RESET D0 //pin GPI016 on ESP , pin RST on LCD
#define PIN_DC    D2 //pin GPIO4 on ESP , pin DC on LCD
#define PIN_SDIN  D3 //pin GPIO0 on ESP , pin SDIN on LCD
#define PIN_SCLK  D4 //pin GPIO2 on ESP  , pin SLCK on LCD
//---------------------------------------------------------------------------------
//The DC pin tells the LCD if we are sending a command or data
#define LCD_COMMAND 0
#define LCD_DATA  1
//---------------------------------------------------------------------------------
//You may find a different size screen, but this one is 84 by 48 pixels
#define LCD_X     84
#define LCD_Y     48
//---------------------------------------------------------------------------------
//This table contains the hex values that represent pixels
//for a font that is 5 pixels wide and 8 pixels high
static const byte ASCII[][5] = {
  {0x00, 0x00, 0x00, 0x00, 0x00} // 20
  , {0x00, 0x00, 0x5f, 0x00, 0x00} // 21 !
  , {0x00, 0x07, 0x00, 0x07, 0x00} // 22 "
  , {0x14, 0x7f, 0x14, 0x7f, 0x14} // 23 #
  , {0x24, 0x2a, 0x7f, 0x2a, 0x12} // 24 $
  , {0x23, 0x13, 0x08, 0x64, 0x62} // 25 %
  , {0x36, 0x49, 0x55, 0x22, 0x50} // 26 &
  , {0x00, 0x05, 0x03, 0x00, 0x00} // 27 '
  , {0x00, 0x1c, 0x22, 0x41, 0x00} // 28 (
  , {0x00, 0x41, 0x22, 0x1c, 0x00} // 29 )
  , {0x14, 0x08, 0x3e, 0x08, 0x14} // 2a *
  , {0x08, 0x08, 0x3e, 0x08, 0x08} // 2b +
  , {0x00, 0x50, 0x30, 0x00, 0x00} // 2c ,
  , {0x08, 0x08, 0x08, 0x08, 0x08} // 2d -
  , {0x00, 0x60, 0x60, 0x00, 0x00} // 2e .
  , {0x20, 0x10, 0x08, 0x04, 0x02} // 2f /
  , {0x3e, 0x51, 0x49, 0x45, 0x3e} // 30 0
  , {0x00, 0x42, 0x7f, 0x40, 0x00} // 31 1
  , {0x42, 0x61, 0x51, 0x49, 0x46} // 32 2
  , {0x21, 0x41, 0x45, 0x4b, 0x31} // 33 3
  , {0x18, 0x14, 0x12, 0x7f, 0x10} // 34 4
  , {0x27, 0x45, 0x45, 0x45, 0x39} // 35 5
  , {0x3c, 0x4a, 0x49, 0x49, 0x30} // 36 6
  , {0x01, 0x71, 0x09, 0x05, 0x03} // 37 7
  , {0x36, 0x49, 0x49, 0x49, 0x36} // 38 8
  , {0x06, 0x49, 0x49, 0x29, 0x1e} // 39 9
  , {0x00, 0x36, 0x36, 0x00, 0x00} // 3a :
  , {0x00, 0x56, 0x36, 0x00, 0x00} // 3b ;
  , {0x08, 0x14, 0x22, 0x41, 0x00} // 3c <
  , {0x14, 0x14, 0x14, 0x14, 0x14} // 3d =
  , {0x00, 0x41, 0x22, 0x14, 0x08} // 3e >
  , {0x02, 0x01, 0x51, 0x09, 0x06} // 3f ?
  , {0x32, 0x49, 0x79, 0x41, 0x3e} // 40 @
  , {0x7e, 0x11, 0x11, 0x11, 0x7e} // 41 A
  , {0x7f, 0x49, 0x49, 0x49, 0x36} // 42 B
  , {0x3e, 0x41, 0x41, 0x41, 0x22} // 43 C
  , {0x7f, 0x41, 0x41, 0x22, 0x1c} // 44 D
  , {0x7f, 0x49, 0x49, 0x49, 0x41} // 45 E
  , {0x7f, 0x09, 0x09, 0x09, 0x01} // 46 F
  , {0x3e, 0x41, 0x49, 0x49, 0x7a} // 47 G
  , {0x7f, 0x08, 0x08, 0x08, 0x7f} // 48 H
  , {0x00, 0x41, 0x7f, 0x41, 0x00} // 49 I
  , {0x20, 0x40, 0x41, 0x3f, 0x01} // 4a J
  , {0x7f, 0x08, 0x14, 0x22, 0x41} // 4b K
  , {0x7f, 0x40, 0x40, 0x40, 0x40} // 4c L
  , {0x7f, 0x02, 0x0c, 0x02, 0x7f} // 4d M
  , {0x7f, 0x04, 0x08, 0x10, 0x7f} // 4e N
  , {0x3e, 0x41, 0x41, 0x41, 0x3e} // 4f O
  , {0x7f, 0x09, 0x09, 0x09, 0x06} // 50 P
  , {0x3e, 0x41, 0x51, 0x21, 0x5e} // 51 Q
  , {0x7f, 0x09, 0x19, 0x29, 0x46} // 52 R
  , {0x46, 0x49, 0x49, 0x49, 0x31} // 53 S
  , {0x01, 0x01, 0x7f, 0x01, 0x01} // 54 T
  , {0x3f, 0x40, 0x40, 0x40, 0x3f} // 55 U
  , {0x1f, 0x20, 0x40, 0x20, 0x1f} // 56 V
  , {0x3f, 0x40, 0x38, 0x40, 0x3f} // 57 W
  , {0x63, 0x14, 0x08, 0x14, 0x63} // 58 X
  , {0x07, 0x08, 0x70, 0x08, 0x07} // 59 Y
  , {0x61, 0x51, 0x49, 0x45, 0x43} // 5a Z
  , {0x00, 0x7f, 0x41, 0x41, 0x00} // 5b [
  , {0x02, 0x04, 0x08, 0x10, 0x20} // 5c
  , {0x00, 0x41, 0x41, 0x7f, 0x00} // 5d ]
  , {0x04, 0x02, 0x01, 0x02, 0x04} // 5e ^
  , {0x40, 0x40, 0x40, 0x40, 0x40} // 5f _
  , {0x00, 0x01, 0x02, 0x04, 0x00} // 60 `
  , {0x20, 0x54, 0x54, 0x54, 0x78} // 61 a
  , {0x7f, 0x48, 0x44, 0x44, 0x38} // 62 b
  , {0x38, 0x44, 0x44, 0x44, 0x20} // 63 c
  , {0x38, 0x44, 0x44, 0x48, 0x7f} // 64 d
  , {0x38, 0x54, 0x54, 0x54, 0x18} // 65 e
  , {0x08, 0x7e, 0x09, 0x01, 0x02} // 66 f
  , {0x0c, 0x52, 0x52, 0x52, 0x3e} // 67 g
  , {0x7f, 0x08, 0x04, 0x04, 0x78} // 68 h
  , {0x00, 0x44, 0x7d, 0x40, 0x00} // 69 i
  , {0x20, 0x40, 0x44, 0x3d, 0x00} // 6a j
  , {0x7f, 0x10, 0x28, 0x44, 0x00} // 6b k
  , {0x00, 0x41, 0x7f, 0x40, 0x00} // 6c l
  , {0x7c, 0x04, 0x18, 0x04, 0x78} // 6d m
  , {0x7c, 0x08, 0x04, 0x04, 0x78} // 6e n
  , {0x38, 0x44, 0x44, 0x44, 0x38} // 6f o
  , {0x7c, 0x14, 0x14, 0x14, 0x08} // 70 p
  , {0x08, 0x14, 0x14, 0x18, 0x7c} // 71 q
  , {0x7c, 0x08, 0x04, 0x04, 0x08} // 72 r
  , {0x48, 0x54, 0x54, 0x54, 0x20} // 73 s
  , {0x04, 0x3f, 0x44, 0x40, 0x20} // 74 t
  , {0x3c, 0x40, 0x40, 0x20, 0x7c} // 75 u
  , {0x1c, 0x20, 0x40, 0x20, 0x1c} // 76 v
  , {0x3c, 0x40, 0x30, 0x40, 0x3c} // 77 w
  , {0x44, 0x28, 0x10, 0x28, 0x44} // 78 x
  , {0x0c, 0x50, 0x50, 0x50, 0x3c} // 79 y
  , {0x44, 0x64, 0x54, 0x4c, 0x44} // 7a z
  , {0x00, 0x08, 0x36, 0x41, 0x00} // 7b {
  , {0x00, 0x00, 0x7f, 0x00, 0x00} // 7c |
  , {0x00, 0x41, 0x36, 0x08, 0x00} // 7d }
  , {0x10, 0x08, 0x08, 0x10, 0x08} // 7e ~
  , {0x78, 0x46, 0x41, 0x46, 0x78} // 7f DEL
};
//---------------------------------------------------------------------------------
//There are two memory banks in the LCD, data/RAM and commands. This
//function sets the DC pin high or low depending, and then sends
//the data byte
void LCDWrite(byte data_or_command, byte data)
{
  digitalWrite(PIN_DC, data_or_command); //Tell the LCD that we are writing either to data or a command

  //Send the data
  digitalWrite(PIN_SCE, LOW);
  shiftOut(PIN_SDIN, PIN_SCLK, MSBFIRST, data);
  digitalWrite(PIN_SCE, HIGH);
}

//---------------------------------------------------------------------------------
void gotoXY(int x, int y)
{
  LCDWrite(0, 0x80 | x);  // Column  x - range: 0 to 84
  LCDWrite(0, 0x40 | y);  // Row     y - range: 0 to 5
}

//This takes a large array of bits and sends them to the LCD
void LCDBitmap(char my_array[])
{
  for (int index = 0; index < (LCD_X * LCD_Y / 8); index++)
  {
    LCDWrite(LCD_DATA, my_array[index]);
  }
}
//---------------------------------------------------------------------------------
//This function takes in a character, looks it up in the font table/array
//And writes it to the screen
//Each character is 8 bits tall and 5 bits wide. We pad one blank column of
//pixels on each side of the character for readability.
void LCDCharacter(char character)
{
  LCDWrite(LCD_DATA, 0x00); //Blank vertical line padding

  for (int index = 0; index < 5; index++)
  {
    LCDWrite(LCD_DATA, ASCII[character - 0x20][index]);
    //0x20 is the ASCII character for Space (' '). The font table starts with this character
  }

  LCDWrite(LCD_DATA, 0x00); //Blank vertical line padding
}

//---------------------------------------------------------------------------------
//Given a string of characters, one by one is passed to the LCD
void LCDString(char *characters)
{
  while (*characters)
  {
    LCDCharacter(*characters++);
  }
}
//---------------------------------------------------------------------------------
//Given a string of characters, one by one is passed to the LCD
void LCDString(String str)
{
  char __str[sizeof(str)], *s;
  str.toCharArray(__str, sizeof(__str));
  s = __str;
  while (*s)
  {
    LCDCharacter(*s++);
  }
}
//---------------------------------------------------------------------------------
//Clears the LCD by writing zeros to the entire screen
void LCDClear(void)
{
  for (int index = 0; index < (LCD_X * LCD_Y / 8); index++)
  {
    LCDWrite(LCD_DATA, 0x00);
  }

  gotoXY(0, 0); //After we clear the display, return to the home position
}

//---------------------------------------------------------------------------------
//This sends the magical commands to the PCD8544
void LCDInit(void)
{
  //Configure control pins
  pinMode(PIN_SCE, OUTPUT);
  pinMode(PIN_RESET, OUTPUT);
  pinMode(PIN_DC, OUTPUT);
  pinMode(PIN_SDIN, OUTPUT);
  pinMode(PIN_SCLK, OUTPUT);

  //Reset the LCD to a known state
  digitalWrite(PIN_RESET, LOW);
  digitalWrite(PIN_RESET, HIGH);

  LCDWrite(LCD_COMMAND, 0x21); //Tell LCD that extended commands follow
  LCDWrite(LCD_COMMAND, 0x32); //Set LCD Vop (Contrast): Try 0xB1(good @ 3.3V) or 0xBF if your display is too dark
  LCDWrite(LCD_COMMAND, 0x04); //Set Temp coefficent  //adafruit 0x04
  LCDWrite(LCD_COMMAND, 0x13); //LCD bias mode 1:48: Try 0x13 or 0x14 //adafruit 0x10

  LCDWrite(LCD_COMMAND, 0x20); //We must send 0x20 before modifying the display control mode
  LCDWrite(LCD_COMMAND, 0x0C); //Set display control, normal mode. 0x0D for inverse
}

#endif
//=============================================================================================================================
#if defined (__ADAFRUIT_NOKIA_INSTALLED__)
#include <Adafruit_GFX.h>      // include Adafruit graphics library
#include <Adafruit_PCD8544.h>  // include Adafruit PCD8544 (Nokia 5110) library

// Nokia 5110 LCD module connections     (CLK, DIN, D/C, CS, RST)
Adafruit_PCD8544 display = Adafruit_PCD8544(D4, D3, D2, D1, D0);

// resolution 84x48

// text size. 1 is default 6x8, 2 is 12x16, 3 is 18x24, etc

void nokiaSetup() {

  // initialize the display
  display.begin();

  // you can change the contrast around to adapt the display
  // for the best viewing!
  display.setContrast(50);
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("text 1");
  display.setCursor(0, 10);
  display.setTextSize(2);
  display.print("text 2");
  display.setCursor(0, 20);
  display.setTextSize(3);
  display.print("txt3");
  display.display();
  delay(5000);
  //display.clearDisplay();
  //display.display();

  //display.clearDisplay();   // clear the screen and buffer
  //display.setTextSize(1);
  //display.setTextColor(BLACK, WHITE);
}

void displayIP() {
  display.setTextColor(BLACK);
  for (int16_t i = 0; i < display.height() / 2; i += 2) {
    display.drawRect(i, i, display.width() - 2 * i, display.height() - 2 * i, BLACK);
    display.display();
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("IP address:");
  display.setCursor(0, 8);
  display.print(WiFi.localIP());
  display.display();
}
#endif
//=============================================================================================================================
#if defined (__ADAFRUIT_OLED__)
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setupOLED() {

  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    DEBUG_println("SSD1306 allocation failed");
    for (;;); // Don't proceed, loop forever
  }

  // Show initial display buffer contents on the screen --
  // the library initializes this with an Adafruit splash screen.
  //display.display();
  //delay(1000); // Pause for 2 seconds

  // Clear the buffer
  display.clearDisplay();

  display.drawRect(0, 0, display.width() - 1, display.height() - 1, SSD1306_WHITE);
  //display.setTextSize(1); // 7/8 pixel high     5/6 pixel wide    21 digits wide
  //display.setTextSize(2); // 14/16 pixel high   10/12 pixel wide  10 digits wide
  //display.setTextSize(3); // 21/24 pixel high   15/18 pixel wide   7 digits wide

  display.setTextSize(2);     // 14/16 pixel high   10/12 pixel wide
  display.setTextColor(SSD1306_WHITE);        // Draw white text
  display.setCursor(22, 3);            // Start at top-left corner
  display.println(F("Chicken"));
  display.setCursor(40, 19);
  display.println(F("COOP"));
  display.setTextSize(1);
  display.setCursor(52, 35);
  display.println(F("Door"));
  display.setCursor(34, 43);
  display.println(F("Controller"));
  display.display(); // Update screen with each newly-drawn rectangle
  delay(3000);
}

void displayIP() {
  if (!ipPrinted) {
    display.clearDisplay();
    display.drawRect(0, 0, display.width(), display.height()-1, SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(31, 3);
    display.print("IP address:");
    display.setCursor(19, 12);
    display.print(WiFi.localIP());
    display.drawLine(0, 20, display.width(), 20, SSD1306_WHITE);
    display.display();
    ipPrinted = true;
  }
}

void displayInfo() {
  display.fillRect(1, 21, display.width() - 2, display.height() - 3, SSD1306_BLACK);
  display.setTextSize(1);
  display.setCursor(4, 22);
  display.print(String(hour())); display.print(":"); display.print(String(niceMinuteSecond(minute()))); display.print(", ");
  display.print(String(month())); display.print("/"); display.print(String(day())); display.print("/"); display.print(String(year()));
  display.setCursor(4, 31);
  display.print("open time:  "); display.print(doorOpeningHour); display.print(":"); display.print(String(niceMinuteSecond(doorOpeningMinute)));
  display.setCursor(4, 40);
  display.print("close time: "); display.print(doorClosingHour); display.print(":"); display.print(String(niceMinuteSecond(doorClosingMinute)));
  display.setCursor(4, 49);
  display.print("Temperature: "); display.print(String(rtc_getTemp() * 1.8 + 32)); display.print("F");
  display.display();
}

void screenSaver() {
  display.clearDisplay();
  display.display();
  ipPrinted = false;
}

void drawCentreString(const char *buf, int x, int y) {
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(buf, x, y, &x1, &y1, &w, &h); //calc width of new string
  display.setCursor(x - w / 2, y);
  display.print(buf);
}
#endif
