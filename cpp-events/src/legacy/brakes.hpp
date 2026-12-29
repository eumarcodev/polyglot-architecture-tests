#pragma once

#include "legacy/globals.hpp"
#include "legacy/recorder.hpp"

namespace onboard::legacy {

inline void apply_brake() {
    g_brake_applied = true;
    record();
}

}  // namespace onboard::legacy
