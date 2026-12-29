#include "canlib/ExtendedDataCanMessage.hpp"

namespace jw {

bool ExtendedDataCanMessage::isExtended() const noexcept {
        return true;
}

FrameType ExtendedDataCanMessage::getType() const noexcept {
    return FrameType::DataExtended;
}

uint32_t ExtendedDataCanMessage::getPriority() const noexcept {
    return static_cast<uint8_t>((getID() >> 26U) & 0x07U);
}

uint32_t ExtendedDataCanMessage::getAddr() const noexcept {
    return static_cast<uint8_t>((getID()) & 0xFFU);
}

uint32_t ExtendedDataCanMessage::getPgn() const noexcept {
    return (getID() >> 8U) & 0x3FFFFU;
}

}  // namespace jw
