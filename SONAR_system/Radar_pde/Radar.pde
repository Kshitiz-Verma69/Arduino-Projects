import processing.serial.*;
import java.awt.event.KeyEvent;
import java.io.IOException;

Serial myPort;

String distance = "";
String data = "";
String noObject;
String angle = "";
float pixsDistance;
int iAngle, iDistance;
int index1 = 0;

void setup() {
  size(1280, 720);
  smooth();
  myPort = new Serial(this, "COM6", 9600);  // ⚠️ Update COM port as needed
  myPort.bufferUntil('.');  // Wait until '.' is received
}

void draw() {
  // Motion blur effect
  noStroke();
  fill(0, 4);
  rect(0, 0, width, height - height * 0.065);

  fill(98, 245, 31);  // Green radar lines
  drawRadar();
  drawLine();
  drawObject();
  drawText();
}

void serialEvent(Serial myPort) {
  data = myPort.readStringUntil('.');
  if (data != null) {
    data = data.trim();  // Remove whitespace and newline
    data = data.substring(0, data.length() - 1);  // Remove the dot

    index1 = data.indexOf(',');
    if (index1 > 0 && index1 < data.length() - 1) {
      angle = data.substring(0, index1);
      distance = data.substring(index1 + 1);
      try {
        iAngle = int(trim(angle));
        iDistance = int(trim(distance));
      } catch (Exception e) {
        println("Invalid data: " + data);
      }
    }
  }
}

void drawRadar() {
  pushMatrix();
  translate(width / 2, height - height * 0.074);
  noFill();
  strokeWeight(2);
  stroke(98, 245, 31);

  // Radar arcs
  arc(0, 0, width - width * 0.0625, width - width * 0.0625, PI, TWO_PI);
  arc(0, 0, width - width * 0.27, width - width * 0.27, PI, TWO_PI);
  arc(0, 0, width - width * 0.479, width - width * 0.479, PI, TWO_PI);
  arc(0, 0, width - width * 0.687, width - width * 0.687, PI, TWO_PI);

  // Radar angle lines
  line(-width / 2, 0, width / 2, 0);
  for (int a = 30; a <= 150; a += 30) {
    line(0, 0, (-width / 2) * cos(radians(a)), (-width / 2) * sin(radians(a)));
  }
  popMatrix();
}

void drawObject() {
  pushMatrix();
  translate(width / 2, height - height * 0.074);
  strokeWeight(9);
  stroke(255, 10, 10);  // Red color
  pixsDistance = iDistance * ((height - height * 0.1666f) * 0.025);

  if (iDistance < 40) {
    line(
      pixsDistance * cos(radians(iAngle)),
      -pixsDistance * sin(radians(iAngle)),
      (width - width * 0.505f) * cos(radians(iAngle)),
      -(width - width * 0.505f) * sin(radians(iAngle))
    );
  }
  popMatrix();
}

void drawLine() {
  pushMatrix();
  strokeWeight(9);
  stroke(30, 250, 60);  // Green sweep line
  translate(width / 2, height - height * 0.074);
  line(0, 0, (height - height * 0.12f) * cos(radians(iAngle)), -(height - height * 0.12f) * sin(radians(iAngle)));
  popMatrix();
}

void drawText() {
  pushMatrix();

  if (iDistance > 40) {
    noObject = "Out of Range";
  } else {
    noObject = "In Range";
  }

  fill(0);
  noStroke();
  rect(0, height - height * 0.0648f, width, height);  // Background for text

  fill(98, 245, 31);
  textSize(25);
  text("10cm", width - width * 0.3854f, height - height * 0.0833f);
  text("20cm", width - width * 0.281f, height - height * 0.0833f);
  text("30cm", width - width * 0.177f, height - height * 0.0833f);
  text("40cm", width - width * 0.0729f, height - height * 0.0833f);

  textSize(40);
  text("Kshitiz Verma", width - width * 0.875f, height - height * 0.0277f);
  text("Angle: " + iAngle + " °", width - width * 0.48f, height - height * 0.0277f);
  if (iDistance < 40) {
    text(" " + iDistance + " cm", width - width * 0.225f, height - height * 0.0277f);
  }

  textSize(25);
  fill(98, 245, 60);
  drawDegreeLabels();

  popMatrix();
}

void drawDegreeLabels() {
  float[] degrees = {30, 60, 90, 120, 150};
  float[] rotations = {-60, -30, 0, 30, 60};

  for (int i = 0; i < degrees.length; i++) {
    resetMatrix();
    translate(
      (width - width * (0.4994f + i * 0.004f)) + width / 2 * cos(radians(degrees[i])),
      (height - height * (0.0907f - i * 0.006f)) - width / 2 * sin(radians(degrees[i]))
    );
    rotate(radians(rotations[i]));
    text(int(degrees[i]) + "°", 0, 0);
  }
}
