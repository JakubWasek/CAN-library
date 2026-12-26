#ifndef CANLIB_DATA_CAN_MESSAGE_HPP
#define CANLIB_DATA_CAN_MESSAGE_HPP

#include <array>
#include <cstddef>
#include <cstdint>
#include <initializer_list>

#include "canlib/CanMessage.hpp"

namespace jw {

class DataCanMessage : public CanMessage {
public:

DataCanMessage() = default;

DataCanMessage(uint32_t id, uint8_t dlc, const std::array<uint8_t, max_dlc>& data ):
CanMessage(id , dlc, max_std_id), m_data(data) {

}

bool isExtended() const noexcept override {
        return false;
}

FrameType getType() const noexcept override {
    return FrameType::DataStandard;
}

std::size_t serialize(uint8_t* buffer, std::size_t buffer_size) const override {
    if (buffer == nullptr) {
        throw std::invalid_argument("ERROR (buffer == nullptr)");
    }
    if (buffer_size < m_id_size + 2 + getDLC()) {
        throw std::out_of_range("ERROR (buffer too small)");
    }

    for (std::size_t i = m_id_size; i > 0; i--) {
        buffer[m_id_size - i] = static_cast<uint8_t>(getID() >> 8 * (i - 1));
    }

    buffer[m_id_size] = static_cast<uint8_t>(getType());
    buffer[m_id_size + 1] = getDLC();

    for (std::size_t i = 0; i < getDLC(); i++) {
        buffer[m_id_size + 2 + i] = m_data[i];
    }

    return m_id_size + 2 + getDLC();
}

constexpr const std::array<uint8_t, max_dlc>& getData() const noexcept {
    return m_data;
}

bool operator==(const DataCanMessage& other) const noexcept {
    return CanMessage::operator==(other)
           && m_data == other.m_data;
}

bool operator!=(const DataCanMessage& other) const noexcept {
    return !(*this == other);
}
uint8_t& operator[](std::size_t index){
    if(index >= getDLC()){
    throw std::invalid_argument("ERROR (out of range)");
    }
    return m_data[index];
}
protected:

uint8_t m_id_size = 2U;

DataCanMessage(uint32_t id, uint8_t dlc, uint32_t max_allowed_id, const std::array<uint8_t, max_dlc>& data ):
CanMessage(id , dlc, max_allowed_id), m_data(data) {

}

private:

std::array<uint8_t, max_dlc> m_data {};

};

}  // namespace jw

#endif  // CANLIB_DATA_CAN_MESSAGE_HPP
