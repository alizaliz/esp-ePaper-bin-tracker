#pragma once

#include <ctime>

#include "collection_types.h"

// Keeps the board's requests to the Auckland Council website light: at most
// one successful fetch a day, a hard daily cap on attempts, a back-off of a
// day or more when the site refuses requests, and a time of night that's
// different for every board, so boards don't all call at once.
namespace fetch_policy {

// Seconds after the nightly wake time that this board refreshes: fixed for
// the board (worked out from its MAC address), between 0 and an hour.
int boardOffsetSeconds();

// Whether to call the Council website now for `address`. `fetched_at` is
// when the shown schedule was last fetched (0 if never) and `pickup` its next
// pickup day. `must_check` asks for a fetch even if one was made today (new
// firmware proving it works); the daily cap and any back-off still apply.
// Logs why when the answer is no.
bool shouldFetch(const Date& today, const char* address, time_t fetched_at, const Date& pickup,
                 bool must_check);

// Records an attempt for `address`: its HTTP status (0 if the site wasn't
// reached) and Retry-After in seconds (0 if none). A Retry-After, with any
// status, is honoured in place of the usual back-off, up to the maximum.
void recordAttempt(const Date& today, const char* address, int http_status, int retry_after_s);

// Whether an HTTP status means the site is refusing this board's requests
// (rather than failing), so retrying soon would only make it worse.
bool isRefusal(int http_status);

}  // namespace fetch_policy
