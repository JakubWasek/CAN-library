#include "canlib/CanMessage.hpp"

#include <stdexcept>

namespace jw {

void CanMessage::setID(uint32_t id) {
        if(id > m_max_allowed_id){
            throw std::invalid_argument("ERROR (id > max_id)");
        }
        m_id = id;
    }
void CanMessage::setDLC(uint8_t dlc) {
        if(dlc > max_dlc){
            throw std::invalid_argument("ERROR (dlc > max_dlc)");
        }
        m_dlc = dlc;
    }


bool CanMessage::operator<(const CanMessage& other) const noexcept {
    return m_id < other.m_id;
}

bool CanMessage::operator==(const CanMessage& other) const noexcept {
    return m_id == other.m_id
           && m_dlc == other.m_dlc
           && isExtended() == other.isExtended()
           && getType() == other.getType();
}
bool CanMessage::operator!=(const CanMessage& other) const noexcept {
    return !(*this == other);
}

}  // namespace jw
