/*EYEBOT SU arduino MEGA
lcd 0.96 inch su 5v gnd comune e scl sul pin 21 e sda sul pin 20
buzzer sul gnd comune e sul pin8
joystick:
pulsante tasto (MS) su pin2 vrx su A0 vry su A1
alimentazione 5v
*/
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define BUZZER 8
#define JOY_Y A1
#define BUTTON 2

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Occhi primissima versione
int eyeWidth = 35;
int eyeHeight = 35;
int baseY = 15;

// Pong
int paddleHeight = 15;
int paddleWidth = 4;
int paddleLeftY = 22;
int paddleRightY = 22;
float ballX, ballY;
float ballSpeedX, ballSpeedY;
int scoreLeft=0, scoreRight=0;
bool gameActive=false;

// --- Musica semplice più veloce ma bassa ---
#define NOTE_C4  262
#define NOTE_D4  294
#define NOTE_E4  330
#define NOTE_F4  349
#define NOTE_G4  392
#define NOTE_A4  440
#define NOTE_B4  494
#define NOTE_C5  523
#define REST 0

int melody[] = { NOTE_C4, NOTE_E4, NOTE_G4, NOTE_C5, NOTE_G4, NOTE_E4, NOTE_C4, REST };
int noteDurations[] = { 4,4,4,4,4,4,4,4 };

int noteIndex = 0;
unsigned long lastNoteTime = 0;

// --- Funzioni occhi ---
void drawEyes(int offsetX, int offsetY){
  display.clearDisplay();
  int leftEyeX = 20 + offsetX;
  int rightEyeX = 70 + offsetX;
  int eyeY = baseY + offsetY;

  display.fillRoundRect(leftEyeX, eyeY, eyeWidth, eyeHeight, 12, WHITE);
  display.fillRoundRect(rightEyeX, eyeY, eyeWidth, eyeHeight, 12, WHITE);

  // Pupille centrali
  display.fillCircle(leftEyeX + eyeWidth/2, eyeY + eyeHeight/2, 6, WHITE);
  display.fillCircle(rightEyeX + eyeWidth/2, eyeY + eyeHeight/2, 6, WHITE);

  display.display();
}

void blink(){
  for(int i = 0; i < eyeHeight/2; i++){
    display.clearDisplay();
    display.fillRoundRect(20, baseY + i, eyeWidth, eyeHeight - 2*i, 12, WHITE);
    display.fillRoundRect(70, baseY + i, eyeWidth, eyeHeight - 2*i, 12, WHITE);
    display.display();
    delay(15);
  }
  delay(80);
  for(int i = eyeHeight/2; i >= 0; i--){
    display.clearDisplay();
    display.fillRoundRect(20, baseY + i, eyeWidth, eyeHeight - 2*i, 12, WHITE);
    display.fillRoundRect(70, baseY + i, eyeWidth, eyeHeight - 2*i, 12, WHITE);
    display.display();
    delay(15);
  }
}

// --- Funzioni Pong ---
void startGame(){
  gameActive=true;
  paddleLeftY=22;
  paddleRightY=22;
  scoreLeft=0;
  scoreRight=0;
  resetBall();
}

void updateGame(){
  int joyVal = analogRead(JOY_Y);
  paddleLeftY = map(joyVal,0,1023,0,SCREEN_HEIGHT-paddleHeight);

  if(ballY>paddleRightY+paddleHeight/2) paddleRightY+=1;
  if(ballY<paddleRightY+paddleHeight/2) paddleRightY-=1;
  if(paddleRightY<0) paddleRightY=0;
  if(paddleRightY>SCREEN_HEIGHT-paddleHeight) paddleRightY=SCREEN_HEIGHT-paddleHeight;

  ballX+=ballSpeedX;
  ballY+=ballSpeedY;

  if(ballX<=paddleWidth && ballY>=paddleLeftY && ballY<=paddleLeftY+paddleHeight){
    ballSpeedX=-ballSpeedX;
    tone(BUZZER,600,100);
  }
  if(ballX>=SCREEN_WIDTH-paddleWidth-1 && ballY>=paddleRightY && ballY<=paddleRightY+paddleHeight){
    ballSpeedX=-ballSpeedX;
    tone(BUZZER,700,100);
  }

  if(ballY<=0 || ballY>=SCREEN_HEIGHT-1) ballSpeedY=-ballSpeedY;

  if(ballX<0){ scoreRight++; tone(BUZZER,400,200); resetBall();}
  if(ballX>SCREEN_WIDTH-1){ scoreLeft++; tone(BUZZER,900,200); resetBall();}

  if(scoreLeft>=5 || scoreRight>=5){
    tone(BUZZER,1200,400);
    gameActive=false;
  }
}

void drawGame(){
  int x = 64;
  display.clearDisplay();
  display.fillRect(ballX, ballY, 2, 2, WHITE);
  display.fillRect(0,paddleLeftY,paddleWidth,paddleHeight,WHITE);
  display.fillRect(SCREEN_WIDTH-paddleWidth,paddleRightY,paddleWidth,paddleHeight,WHITE);
  display.setTextSize(4);
  display.setTextColor(WHITE);
  display.setCursor(20,0);
  display.print(scoreLeft);
  display.setCursor(SCREEN_WIDTH-40,0);
  display.print(scoreRight);
  for (int y = 63; y >= 0; y -= 8) {
    display.drawLine(x, y, x, y - 4, WHITE); 
  }
  display.display();
}

void resetBall(){
  ballX=SCREEN_WIDTH/2;
  ballY=SCREEN_HEIGHT/2;
  ballSpeedX=(random(0,2)==0 ? 2 : -2);
  ballSpeedY=(random(0,2)==0 ? 2 : -2);
}

// --- Musica più veloce ma bassa ---
void playMelodyStep(){
  if(millis() - lastNoteTime > 200){ // più veloce
    int note = melody[noteIndex];
    int dur = 500 / noteDurations[noteIndex]; 
    if(note != REST) tone(BUZZER, note/2, dur); // più bassa
    lastNoteTime = millis();
    noteIndex++;
    if(noteIndex >= sizeof(melody)/sizeof(int)) noteIndex=0;
  }
}

void setup(){
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);
  display.begin(SSD1306_SWITCHCAPVCC,0x3C);
  display.clearDisplay();
}

void loop(){
  if(!gameActive){
    // Animazione occhi primissima versione
    drawEyes(-10,0); delay(400);
    drawEyes(10,0); delay(400);
    drawEyes(0,-5); delay(400);
    drawEyes(0,5); delay(400);
    drawEyes(0,0); delay(400);

    blink();
    playMelodyStep();

    if(digitalRead(BUTTON)==LOW){
      tone(BUZZER,800,150);
      delay(200);
      startGame();
    }
  } else {
    updateGame();
    drawGame();
    delay(20);
  }
}