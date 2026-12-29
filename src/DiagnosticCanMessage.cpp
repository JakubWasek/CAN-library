#include "canlib/DiagnosticCanMessage.hpp"

#include <stdexcept>

namespace jw {

FrameType DiagnosticCanMessage::getType() const noexcept {
    return FrameType::Diagnostic;
}

uint32_t DiagnosticCanMessage::geSID() const noexcept {
    return getData()[1];
}

uint32_t DiagnosticCanMessage::gePID() const noexcept {
    return getData()[2];
}

std::array<uint8_t, 5> DiagnosticCanMessage::getAnswer() const noexcept {
    return {getData()[3], getData()[4], getData()[5], getData()[6], getData()[7]};
}


}  // namespace jw
