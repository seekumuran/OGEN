#include "Ogen/Core/Events.h"

namespace Ogen {
    EventBus& GlobalEvents() {
        static EventBus bus;
        return bus;
    }
}
