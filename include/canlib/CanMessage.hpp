#ifndef CANLIB_CAN_MESSAGE_HPP
#define CANLIB_CAN_MESSAGE_HPP

#include <cstddef>
#include <cstdint>

#include "canlib/CanConfig.hpp"
#include <stdexcept>

namespace jw {

class CanMessage {
public:

constexpr uint32_t getID() const noexcept{
        return m_id;
    }
constexpr uint8_t getDLC() const noexcept{
        return m_dlc;
    }
void setID(uint32_t id) {
        if(id > m_max_allowed_id){
            throw std::invalid_argument("ERROR (id > max_id)");
        }
        m_id = id;
    }
void setDLC(uint8_t dlc) {
        if(dlc > max_dlc){
            throw std::invalid_argument("ERROR (dlc > max_dlc)");
        }
        m_dlc = dlc;
    }

bool operator<(const CanMessage& other) const noexcept {
    return m_id < other.m_id;
}

bool operator==(const CanMessage& other) const noexcept {
    return m_id == other.m_id
           && m_dlc == other.m_dlc
           && isExtended() == other.isExtended()
           && getType() == other.getType();
}
bool operator!=(const CanMessage& other) const noexcept {
    return !(*this == other);
}

virtual bool isExtended() const noexcept = 0;
virtual FrameType getType() const noexcept = 0;
virtual std::size_t serialize(uint8_t* buffer, std::size_t buffer_size) const = 0;

virtual ~CanMessage() = default;

protected:

CanMessage() = default;

CanMessage(uint32_t i, uint8_t d, uint32_t mi) : m_id(i), m_dlc(d), m_max_allowed_id(mi)
{
        if(m_dlc > max_dlc){
            throw std::invalid_argument("ERROR (dlc > max_dlc)");
        }
        if(m_id > m_max_allowed_id){
            throw std::invalid_argument("ERROR (id > max_id)");
        }
    }

private:

uint32_t m_id {};
uint8_t m_dlc {};
uint32_t m_max_allowed_id {};
};

}  // namespace jw

#endif  // CANLIB_CAN_MESSAGE_HPP
