#include "FishlakeEventOrder.h"
#include <cassert>
using namespace fishlake;

int main()
{
    Alarm normal{STATE_NORMAL, REASON_CHANGE, 1, 14, 1150530, 12, 0};
    Alarm delayedUnknown{STATE_UNKNOWN, REASON_CHANGE, 1, 13, 1147867, 11, 0};
    assert(!newerEvent(delayedUnknown, normal));
    assert(newerEvent(normal, delayedUnknown));
    assert(!newerEvent(normal, normal));

    Alarm freshRead{STATE_NORMAL, REASON_DM, 1, 15, 1200000, 12, 0};
    Alarm queuedOld{STATE_UNKNOWN, REASON_CHANGE, 1, 16, 1147867, 11, 0};
    assert(newerEvent(freshRead, normal));
    assert(!newerEvent(queuedOld, freshRead));

    Alarm boot{STATE_UNKNOWN, REASON_BOOT, 1, 1, 20, 1, 0};
    assert(newerEvent(boot, freshRead));
    boot.seq = 17;
    assert(!newerEvent(boot, freshRead));

    Alarm beforeWrap{STATE_NORMAL, REASON_CHANGE, 1, 20, 0xfffffff0UL, 12, 0};
    Alarm afterWrap{STATE_ALARM, REASON_CHANGE, 0, 21, 100, 13, 0};
    assert(newerEvent(afterWrap, beforeWrap));
    assert(!newerEvent(beforeWrap, afterWrap));
    afterWrap.up_ms = beforeWrap.up_ms;
    assert(newerEvent(afterWrap, beforeWrap));
}
