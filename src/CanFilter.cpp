#include "canlib/CanFilter.hpp"

namespace jw {

void CanFilter::setFilter(uint32_t filter){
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

void CanFilter::setMask(uint32_t mask){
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

void CanFilter::setExtended_only(bool extended){
    m_extended_only = extended;
}

bool CanFilter::operator==(const CanFilter& other) const noexcept {
    return m_filter_id == other.m_filter_id 
            && m_mask == other.m_mask
            && m_extended_only == other.m_extended_only; 
}

bool CanFilter::operator!=(const CanFilter& other) const noexcept {
    return !(*this == other);
}


bool CanFilter::matches(const CanMessage& msg) const noexcept {
    if(m_extended_only == true && msg.isExtended() == false ){
        return false;
    }else{
        return (msg.getID() & m_mask) == (m_filter_id & m_mask);
    }
}

}  // namespace jw
