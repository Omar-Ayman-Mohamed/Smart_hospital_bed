import processing.serial.*;
Serial port;    // Create an object from Serial class
String val;     // Data received from the serial port

void setup() {
  port = new Serial(this, "COM3", 9600);
  size(500, 500);

}

void draw() {
  if ( port.available() > 0)
  { // If data is available,
    val = port.readStringUntil('\n');    
    // read it and store it in val
  }
  background(255);
  fill(0);    // STEP 4 Specify font color
  if(val==null){
  val="no value send";}
  text(val,10,100);   // STEP 5 Display Text
  println(val); //print out in the console
}
