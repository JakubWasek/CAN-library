#ifndef CANLIB_VIRTUAL_CAN_BUS_HPP
#define CANLIB_VIRTUAL_CAN_BUS_HPP

#include <array>
#include <cstddef>

#include "canlib/CanFilter.hpp"
#include "canlib/ExtendedDataCanMessage.hpp"
#include "canlib/ICanTransceiver.hpp"

namespace jw {

class VirtualCanBus : public ICanTransceiver {
public:

VirtualCanBus() = default;

VirtualCanBus(const CanFilter& filter): m_filter(&filter){

}

std::size_t buffer() const noexcept override{
    return m_count;
}

bool send(const DataCanMessage& msg) override {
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

bool receive(ExtendedDataCanMessage& out_msg) override {
    if(m_count == 0){
        return false;
    }
    int best_idx = 0;
    for(int i = 1; i<m_count; i++){
        if(m_queue[i-1] < m_queue[i]){
            best_idx = i-1;
        }
    
    }
    out_msg = m_queue[best_idx];
    m_count --;
    for (int i = best_idx + 1U; i < m_count; i++) {
        m_queue[i - 1U] = m_queue[i];
    }
    m_count--;
    return true;
}

private:
std::array<ExtendedDataCanMessage, 16> m_queue {};
std::size_t m_count = 0;
const CanFilter* m_filter = nullptr;
};

}  // namespace jw

#endif  // CANLIB_VIRTUAL_CAN_BUS_HPP
