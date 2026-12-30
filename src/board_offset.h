#pragma once

// Spreads boards' requests out, so they don't all call the weather and
// update servers at the same moment each night.
namespace board_offset {

// Seconds after the nightly wake time that this board refreshes: fixed for
// the board (worked out from its MAC address), between 0 and an hour.
int seconds();

}  // namespace board_offset
