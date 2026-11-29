#pragma once
#include "../common/Models.h"

struct Request {
    Parcel* parcel;
    long long arrival;
};

// Higher priority wins; on a tie, the earlier arrival wins.
inline bool higherPriority(Request a, Request b) {
    if (a.parcel->priority != b.parcel->priority)
        return a.parcel->priority > b.parcel->priority;
    return a.arrival < b.arrival;
}
