/******************************************************************************
 *                                                                            *
 * Copyright (C) 2022 MachineWare GmbH                                        *
 * All Rights Reserved                                                        *
 *                                                                            *
 * This is work is licensed under the terms described in the LICENSE file     *
 * found in the root directory of this source tree.                           *
 *                                                                            *
 ******************************************************************************/

#include "can_vcml.h"

namespace vcml {

u8 len2dlc(size_t len) {
    if (len > 64)
        return 0xf;
    if (len <= 8)
        return len;
    if (len <= 12)
        return 9;
    if (len <= 16)
        return 10;
    if (len <= 20)
        return 11;
    if (len <= 24)
        return 12;
    if (len <= 32)
        return 13;
    if (len <= 40)
        return 14;
    return 15;
}

size_t dlc2len(u8 dlc) {
    static const size_t len[16] = { 0, 1,  2,  3,  4,  5,  6,  7,
                                    8, 12, 16, 20, 24, 32, 48, 64 };
    return len[dlc & 0xf];
}

bool can_frame::operator==(const can_frame& other) {
    return msgid == other.msgid && dlc == other.dlc && flags == other.flags &&
           memcmp(data, other.data, length()) == 0;
}

bool can_frame::operator!=(const can_frame& other) {
    return !operator==(other);
}


} // namespace vcml
