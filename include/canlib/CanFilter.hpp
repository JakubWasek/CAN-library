#ifndef CANLIB_CAN_FILTER_HPP
#define CANLIB_CAN_FILTER_HPP

#include <cstdint>

#include "canlib/CanMessage.hpp"

namespace jw {

/**
 * @brief Software CAN acceptance filter matching frames by ID, bitmask, and frame format.
 */
class CanFilter {
public:
    /** @brief Default constructor accepting all frames (mask = 0). */
    CanFilter() = default;

    /**
     * @brief Parametric constructor configuring mode, bitmask, and target ID.
     * @param e If true, accepts only 29-bit extended frames.
     * @param m Bitmask (1 = bit must match, 0 = don't care).
     * @param f Target reference CAN identifier.
     * @throws std::invalid_argument If filter ID exceeds max_ext_id.
     */
    CanFilter(bool e, uint32_t m, uint32_t f) : m_extended_only(e), m_mask(m), m_filter_id(f) {
        if (f > max_ext_id) {
            throw std::invalid_argument("ERROR (Filter > max_ext)");
        }
        if (m > max_ext_id) {
            throw std::invalid_argument("ERROR (Mask > max_ext)");
        }
    }

    /**
     * @brief Returns the active bitmask.
     * @return Filter bitmask.
     */
    constexpr uint32_t getMask() const noexcept {
        return m_mask;
    }

    /**
     * @brief Returns the reference filter identifier.
     * @return Reference CAN ID.
     */
    constexpr uint32_t getFilter() const noexcept {
        return m_filter_id;
    }

    /**
     * @brief Indicates whether only 29-bit extended frames are accepted.
     * @return true if restricted to extended frames.
     */
    constexpr bool getExtended_only() const noexcept {
        return m_extended_only;
    }

    /**
     * @brief Sets the reference filter ID with range validation.
     * @param filter New reference CAN ID.
     * @throws std::invalid_argument If filter exceeds the active ID limit.
     */
    void setFilter(uint32_t filter);

    /**
     * @brief Sets the filter bitmask with range validation.
     * @param mask New bitmask.
     * @throws std::invalid_argument If mask exceeds the active ID limit.
     */
    void setMask(uint32_t mask);

    /**
     * @brief Enables or disables extended-only (29-bit) filtering mode.
     * @param extended true to accept only 29-bit frames.
     */
    void setExtended_only(bool extended);

    /**
     * @brief Compares two filters for identical configuration.
     * @param other Filter to compare against.
     * @return true if ID, mask, and mode are equal.
     */
    bool operator==(const CanFilter& other) const noexcept;

    /**
     * @brief Checks inequality between two filters.
     * @param other Filter to compare against.
     * @return true if configurations differ.
     */
    bool operator!=(const CanFilter& other) const noexcept;

    /**
     * @brief Evaluates whether a CAN frame passes this acceptance filter.
     * @param msg CAN frame (checked polymorphically via CanMessage).
     * @return true if the frame is accepted, false otherwise.
     */
    bool matches(const CanMessage& msg) const noexcept;

private:
    bool m_extended_only {};
    uint32_t m_mask {};
    uint32_t m_filter_id {};
};

}  // namespace jw

#endif  // CANLIB_CAN_FILTER_HPP
