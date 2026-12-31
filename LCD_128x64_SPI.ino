// LCD-only test: your Digispark sketch's sequence on ESP-12E pins.
// LCD: 1 GND, 2 5V (ideally via 1N4148), 4 D0, 5 D7, 6 D5
#define CS  D0
#define SID D7
#define CLK D5

void sendByte(uint8_t v) {
  for (uint8_t i = 0; i < 8; i++, v <<= 1) {
    digitalWrite(SID, (v & 0x80) ? HIGH : LOW);
    delayMicroseconds(4);
    digitalWrite(CLK, HIGH);
    delayMicroseconds(4);
    digitalWrite(CLK, LOW);
  }
}

void send(uint8_t first, uint8_t v) {   // 0xF8 command, 0xFA data
  sendByte(first);
  sendByte(v & 0xF0);
  sendByte(v << 4);
  delayMicroseconds(100);
}

void text(uint8_t address, const char *s) {
  send(0xF8, address);
  while (*s) send(0xFA, *s++);
}

void setup() {
  pinMode(CS, OUTPUT);
  pinMode(SID, OUTPUT);
  pinMode(CLK, OUTPUT);
  digitalWrite(CLK, LOW);
  digitalWrite(CS, HIGH);    // held HIGH, as on the Digispark
}

void loop() {                 // repeats, so no re-plugging is needed
  static unsigned count = 0;
  delay(1000);
  send(0xF8, 0x30); delay(1);
  send(0xF8, 0x0C); delay(1);
  send(0xF8, 0x01); delay(20);
  send(0xF8, 0x06); delay(1);
  char line[17];
  snprintf(line, sizeof(line), "Count %u", ++count);
  text(0x80, "LCD Display Test");
  text(0x90, "0123456789");
  text(0x88, "Line 3");
  text(0x98, line);
  delay(2000);
}
