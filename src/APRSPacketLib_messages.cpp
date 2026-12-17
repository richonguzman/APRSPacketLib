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

// APRSPacketLib - status, messages and acks

#include <APRSPacketLib.h>
#include "APRSPacketLib_internal.h"

namespace APRSPacketLib {

    String generateStatusPacket(const String& callsign, const String& tocall, const String& path, const String& status) {
        return generateBasePacket(callsign, tocall, path) + ":>"  + status;
    }

    String generateMessagePacket(const String& callsign, const String& tocall, const String& path, const String& addressee, const String& message) {
        String processedMessage = message;
        processedMessage.trim();
        return generateBasePacket(callsign, tocall, path) + "::" + formatAddressee(addressee) + ":" + processedMessage;
    }

    // Builds the ack text for a received message: "hola{12" -> "ack12", "hola{MM}AA" -> "ackMM}AA" (APRS 1.2c reply-acks).
    // Returns "" when the message has no message ID (no ack requested, APRS101 ch.14).
    String generateAckMessage(const String& receivedMessage) {
        int leftCurlyBraceIndex = receivedMessage.lastIndexOf('{');
        if (leftCurlyBraceIndex == -1) return "";
        String messageId = receivedMessage.substring(leftCurlyBraceIndex + 1);
        messageId.trim();
        if (messageId.length() == 0) return "";
        return "ack" + messageId;
    }

    // Builds the complete ack packet, ready to transmit ("" when no ack was requested)
    String generateAckPacket(const String& callsign, const String& tocall, const String& path, const String& addressee, const String& receivedMessage) {
        String ackMessage = generateAckMessage(receivedMessage);
        if (ackMessage == "") return "";
        return generateMessagePacket(callsign, tocall, path, addressee, ackMessage);
    }

}
