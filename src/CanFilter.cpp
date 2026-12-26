#include "canlib/CanFilter.hpp"

namespace jw {

bool CanFilter::matches(const CanMessage& msg) const noexcept {
    if(m_extended_only == true && msg.isExtended() == false ){
        return false;
    }else{
        return (msg.getID() & m_mask) == (m_filter_id & m_mask);
    }
}

}  // namespace jw
