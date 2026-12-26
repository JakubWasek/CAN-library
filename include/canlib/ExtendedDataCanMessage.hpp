#ifndef CANLIB_EXTENDED_DATA_CAN_MESSAGE_HPP
#define CANLIB_EXTENDED_DATA_CAN_MESSAGE_HPP

#include <cstdint>
#include <initializer_list>

#include "canlib/DataCanMessage.hpp"

namespace jw {

class ExtendedDataCanMessage : public DataCanMessage {
public:

ExtendedDataCanMessage() : DataCanMessage(0U, 0U, max_ext_id, {}) {
    m_id_size = 4U;
}

ExtendedDataCanMessage(uint32_t id, uint8_t dlc, const std::array<uint8_t, max_dlc>& data): 
DataCanMessage(id, dlc, max_ext_id, data) {
    m_id_size = 4U;
}


bool isExtended() const noexcept override {
        return true;
}

FrameType getType() const noexcept override {
    return FrameType::DataExtended;
}

uint32_t getPriority() const noexcept {
    return static_cast<uint8_t>((getID() >> 26U) & 0x07U);
}

uint32_t getAddr() const noexcept {
    return static_cast<uint8_t>((getID()) & 0xFFU);
}

uint32_t getPgn() const noexcept {
    return (getID() >> 8U) & 0x3FFFFU;
}


protected:

private:

};

}  // namespace jw

#endif  // CANLIB_EXTENDED_DATA_CAN_MESSAGE_HPP
