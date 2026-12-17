/* Copyright (C) 2026 Ricardo Guzman - CE2RXU
 *
 * This file is part of APRSPacketLib.
 *
 * APRSPacketLib is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * APRSPacketLib is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with APRSPacketLib. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef APRSPACKETLIB_H
#define APRSPACKETLIB_H

#include <Arduino.h>

struct APRSPacket {
    String  header;     //  (if packet is Third-Packet)
    String  sender;     //  Source Address      = sender
    String  tocall;     //  Destination Address = tocall
    String  path;
    String  addressee;
    String  payload;
    int     type;
    String  symbol;
    String  overlay;
    float   latitude;
    float   longitude;
    int     course;
    int     speed;
    int     altitude;
    String  miceType;
    int     rssi;
    float   snr;
    int     freqError;
};

struct gpsLatitudeStruct {
	uint8_t degrees;
	uint8_t minutes;
	uint8_t minuteHundredths;
	uint8_t north;
};

struct gpsLongitudeStruct {
	uint8_t degrees;
	uint8_t minutes;
	uint8_t minuteHundredths;
	uint8_t east;
};

namespace APRSPacketLib {

    bool    validateMicE(const String& micE);
    bool    checkNocall(const String& callsign);
    String  checkForStartingBytes(const String& packet);

    String  generateBasePacket(const String& callsign, const String& tocall, const String& path);

    String  generateStatusPacket(const String& callsign, const String& tocall, const String& path, const String& status);
    String  generateMessagePacket(const String& callsign, const String& tocall, const String& path, const String& addressee, const String& message);
    String  generateAckMessage(const String& receivedMessage);
    String  generateAckPacket(const String& callsign, const String& tocall, const String& path, const String& addressee, const String& receivedMessage);
    String  generateAPRSISPacket(const String& packet);

    String  generateDigipeatedPacket(const String& packet, const String &callsign, const String& path);

    String  encodeGPSIntoBase91(float latitude, float longitude, float course, float speed, const String& symbol, bool sendAltitude = false, int altitude = 0, bool sendStandingUpdate = false, int ambiguityLevel = 0);
    String  generateBase91GPSBeaconPacket(const String& callsign, const String& tocall, const String& path, const String& overlay, const String& gpsData);

    float   decodeBase91EncodedLatitude(const String& encodedLatitude);
    float   decodeBase91EncodedLongitude(const String& encodedLongitude);

    String  generateMiceGPSBeaconPacket(const String& miceMsgType, const String& callsign, const String& symbol, const String& overlay, const String& path, float latitude, float longitude, float course, float speed, int altitude, int ambiguityLevel = 0);

    APRSPacket processReceivedPacket(const String& receivedPacket, int rssi, float snr, int freqError);

}

#endif
