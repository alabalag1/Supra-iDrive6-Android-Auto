// Host check (rhmiapp-65): the default control-port probe must never wait; nothing listens on 52790 here.
#include <string>
#include "../rhmiapp/nbt_aad_app.cpp"
#include <assert.h>
#include <stdio.h>
int main() {
    for (int i = 0; i < 5; ++i) {
        uint32_t t0 = nowMs();
        bool busy = controlPortBusy();
        uint32_t dt = nowMs() - t0;
        assert(!busy && dt < 20);
        t0 = nowMs();
        DaemonState d = readDaemonState();               // no state file on the host: the probe path
        dt = nowMs() - t0;
        assert(d.pid == 0 && dt < 20);
    }
    uint32_t t0 = nowMs();
    assert(!controlPortBusy(true));                      // driver-action path still waits for an answer
    assert(nowMs() - t0 >= 150);
    puts("probe ok");
    return 0;
}
