#ifndef CANLIB_CAN_FILTER_HPP
#define CANLIB_CAN_FILTER_HPP

#include <cstdint>

#include "canlib/CanMessage.hpp"

namespace jw {

class CanFilter {
public:

CanFilter() = default;

CanFilter(bool e, uint32_t m, uint32_t f): m_extended_only(e), m_mask(m), m_filter_id(f) {
    if(f > max_ext_id){
            throw std::invalid_argument("ERROR (Filter > max_ext)");
        }
    if(m > max_ext_id){
        }
}

constexpr uint32_t getMask() const noexcept{
    return m_mask;
} 

constexpr uint32_t getFilter() const noexcept{
    return m_filter_id;
}

constexpr bool getExtended_only() const noexcept{
    return m_extended_only;
}

void setFilter(uint32_t filter){
if(m_extended_only == true){
        if(filter > max_ext_id){
            throw std::invalid_argument("ERROR (Filter > max_ext)");
        }else{
            m_filter_id = filter;
        }
    }else{
        if(filter > max_std_id){
            throw std::invalid_argument("ERROR (Filter > max_std)");
        }else{
            m_filter_id = filter;
        }
    }
}

void setMask(uint32_t mask){
    if(m_extended_only == true){
        if(mask > max_ext_id){
            throw std::invalid_argument("ERROR (Mask > max_ext_id)");
        }else{
            m_mask = mask;
        }
    }else{
        if(mask > max_std_id){
            throw std::invalid_argument("ERROR (Mask > max_std_id)");
        }else{
            m_mask = mask;
        }
    }
}

void setExtended_only(bool extended){
    m_extended_only = extended;
}

bool operator==(const CanFilter& other) const noexcept {
    return m_filter_id == other.m_filter_id 
            && m_mask == other.m_mask
            && m_extended_only == other.m_extended_only; 
}

bool operator!=(const CanFilter& other) const noexcept {
    return !(*this == other);
}

bool matches(const CanMessage& msg) const noexcept;

private:

bool m_extended_only {};
uint32_t m_mask {};
uint32_t m_filter_id {};
};

}  // namespace jw

#endif  // CANLIB_CAN_FILTER_HPP
