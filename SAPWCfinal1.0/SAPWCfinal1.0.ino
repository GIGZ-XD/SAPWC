#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "SAPWC_Boat";
const char* password = "12345678";

ESP8266WebServer server(80);

// ===== Movement Driver =====
#define L_IN1 D1
#define L_IN2 D2
#define MOVE_ENA D3

#define R_IN1 D5
#define R_IN2 D6
#define MOVE_ENB D4

// ===== Filtration Driver =====
#define FILT_IN1 D7
#define FILT_IN2 D8

#define FILT_PWM D0

int moveSpeed = 800;
int filterSpeed = 700;

// ==========================
void stopBoat()
{
  digitalWrite(L_IN1, LOW);
  digitalWrite(L_IN2, LOW);

  digitalWrite(R_IN1, LOW);
  digitalWrite(R_IN2, LOW);
}

void forward()
{
  digitalWrite(L_IN1, HIGH);
  digitalWrite(L_IN2, LOW);

  digitalWrite(R_IN1, HIGH);
  digitalWrite(R_IN2, LOW);

  analogWrite(MOVE_ENA, moveSpeed);
  analogWrite(MOVE_ENB, moveSpeed);
}

void backward()
{
  digitalWrite(L_IN1, LOW);
  digitalWrite(L_IN2, HIGH);

  digitalWrite(R_IN1, LOW);
  digitalWrite(R_IN2, HIGH);

  analogWrite(MOVE_ENA, moveSpeed);
  analogWrite(MOVE_ENB, moveSpeed);
}

void left()
{
  digitalWrite(L_IN1, LOW);
  digitalWrite(L_IN2, HIGH);

  digitalWrite(R_IN1, HIGH);
  digitalWrite(R_IN2, LOW);

  analogWrite(MOVE_ENA, moveSpeed);
  analogWrite(MOVE_ENB, moveSpeed);
}

void right()
{
  digitalWrite(L_IN1, HIGH);
  digitalWrite(L_IN2, LOW);

  digitalWrite(R_IN1, LOW);
  digitalWrite(R_IN2, HIGH);

  analogWrite(MOVE_ENA, moveSpeed);
  analogWrite(MOVE_ENB, moveSpeed);
}

// ==========================

void filterOn()
{
  digitalWrite(FILT_IN1, HIGH);
  digitalWrite(FILT_IN2, LOW);

  analogWrite(FILT_PWM, filterSpeed);
}

void filterOff()
{
  analogWrite(FILT_PWM, 0);

  digitalWrite(FILT_IN1, LOW);
  digitalWrite(FILT_IN2, LOW);
}

// ==========================

String webpage()
{
  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>SAPWC Boat</title>
<style>
body{
font-family:Arial;
text-align:center;
}

button{
width:120px;
height:60px;
font-size:18px;
margin:5px;
}

.slider{
width:300px;
}
</style>
</head>

<body>

<h2>SAPWC Boat Control</h2>

<a href="/forward"><button>Forward</button></a><br><br>

<a href="/left"><button>Left</button></a>
<a href="/stop"><button>Stop</button></a>
<a href="/right"><button>Right</button></a>

<br><br>

<a href="/backward"><button>Backward</button></a>

<br><br><hr>

<h3>Movement Speed</h3>

<form action="/setMove">
<input type="range" min="0" max="1023" name="speed" class="slider">
<input type="submit" value="Set">
</form> 

<hr>

<h3>Filtration</h3>

<a href="/filteron"><button>Filter ON</button></a>
<a href="/filteroff"><button>Filter OFF</button></a>

<br><br>

<form action="/setFilter">
<input type="range" min="0" max="1023" name="speed" class="slider">
<input type="submit" value="Set Filter Speed">
</form>

</body>
</html>
)rawliteral";

  return page;
}

// ==========================

void handleRoot()
{
  server.send(200, "text/html", webpage());
}

void setup()
{
  Serial.begin(115200);

  pinMode(L_IN1, OUTPUT);
  pinMode(L_IN2, OUTPUT);

  pinMode(R_IN1, OUTPUT);
  pinMode(R_IN2, OUTPUT);

  pinMode(FILT_IN1, OUTPUT);
  pinMode(FILT_IN2, OUTPUT);

  pinMode(MOVE_ENA, OUTPUT);
  pinMode(MOVE_ENB, OUTPUT);

  pinMode(FILT_PWM, OUTPUT);

  analogWriteRange(1023);

  stopBoat();
  filterOff();

  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.println("WiFi Started");
  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);

  server.on("/forward", [](){
    forward();
    handleRoot();
  });

  server.on("/backward", [](){
    backward();
    handleRoot();
  });

  server.on("/left", [](){
    left();
    handleRoot();
  });

  server.on("/right", [](){
    right();
    handleRoot();
  });

  server.on("/stop", [](){
    stopBoat();
    handleRoot();
  });

  server.on("/filteron", [](){
    filterOn();
    handleRoot();
  });

  server.on("/filteroff", [](){
    filterOff();
    handleRoot();
  });

  server.on("/setMove", [](){
    moveSpeed = server.arg("speed").toInt();
    handleRoot();
  });

  server.on("/setFilter", [](){
    filterSpeed = server.arg("speed").toInt();
    handleRoot();
  });

  server.begin();
}

void loop()
{
  server.handleClient();
}