#pragma once
// nlohmann/json (MIT, vendor/nlohmann), private to OgenCad.
#if defined(_MSC_VER)
#pragma warning(push, 0)
#endif
#include <json.hpp>
#if defined(_MSC_VER)
#pragma warning(pop)
#endif

namespace Ogen::Cad {
    using json = nlohmann::json;
}
