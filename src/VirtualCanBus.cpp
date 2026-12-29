#include "canlib/VirtualCanBus.hpp"

namespace jw {

std::size_t VirtualCanBus::buffer() const noexcept {
    return m_count;
}

bool VirtualCanBus::send(const DataCanMessage& msg) {
        if(m_count >= 16 ){
            return false;
        }
        if (m_filter != nullptr && !m_filter->matches(msg)){
            return false; 
        }
        m_queue[m_count] = ExtendedDataCanMessage(msg.getID(), msg.getDLC(), msg.getData());
        m_count ++;
        return true;
}

bool VirtualCanBus::receive(ExtendedDataCanMessage& out_msg) {
    if(m_count == 0){
        return false;
    }
   std::size_t best_idx = 0;
    for (std::size_t i = 1; i < m_count; i++) {
        if (m_queue[i] < m_queue[best_idx]) {
            best_idx = i;
        }
    }
    out_msg = m_queue[best_idx];
    for (std::size_t i = best_idx + 1; i < m_count; i++) {
        m_queue[i - 1] = m_queue[i];
    }
    m_count--;
    return true;
}

}  // namespace jw
