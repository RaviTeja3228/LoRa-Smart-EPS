#include <SPI.h>
#include <LoRa.h>
constexpr bool RF_ENABLED=false;
constexpr long RF_HZ=865200000L;
bool radioOK=false;
void setup(){
 Serial.begin(115200);
 if(!RF_ENABLED){Serial.println("RF disabled: configure permitted region settings first.");return;}
 SPI.begin(18,19,23,5);LoRa.setPins(5,27,26);
 radioOK=LoRa.begin(RF_HZ);
 if(radioOK){LoRa.setSpreadingFactor(7);LoRa.setSignalBandwidth(125E3);LoRa.setCodingRate4(5);LoRa.enableCrc();}
}
void loop(){
 if(!radioOK){delay(1000);return;}
 int len=LoRa.parsePacket();
 if(len){while(LoRa.available())Serial.write(LoRa.read());Serial.print(",RSSI=");Serial.print(LoRa.packetRssi());Serial.print(",SNR=");Serial.println(LoRa.packetSnr());}
}

