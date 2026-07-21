#include "domain/Types.hpp"

namespace exchange {

static_assert(sizeof(Order::id) == sizeof(std::uint64_t));

} // namespace exchange

