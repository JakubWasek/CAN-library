#include "canlib/DataCanMessage.hpp"

#include <algorithm>
#include <stdexcept>

namespace jw {

bool DataCanMessage::isExtended() const noexcept {
        return false;
}

FrameType DataCanMessage::getType() const noexcept {
    return FrameType::DataStandard;
}

std::size_t DataCanMessage::serialize(uint8_t* buffer, std::size_t buffer_size) const {
    if (buffer == nullptr) {
        throw std::invalid_argument("ERROR (buffer == nullptr)");
    }
    if (buffer_size < static_cast<std::size_t>(m_id_size + 2U + getDLC())) {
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

bool DataCanMessage::operator==(const DataCanMessage& other) const noexcept {
    return CanMessage::operator==(other)
           && m_data == other.m_data;
}

bool DataCanMessage::operator!=(const DataCanMessage& other) const noexcept {
    return !(*this == other);
}
uint8_t& DataCanMessage::operator[](std::size_t index){
    if(index >= getDLC()){
    throw std::invalid_argument("ERROR (out of range)");
    }
    return m_data[index];
}

}  // namespace jw
