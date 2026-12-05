#include <NKThreading/NkThreadPool.h>
#include <NKThreading/NkSemaphore.h>
#include <cstdio>

using namespace nkentseu::threading;

void Tester(bool basseEnPremier)
{
    NkThreadPool pool(1);
    NkSemaphore depart(0);
    NkSemaphore pret(0);
    int ordre[2] = {};
    int index = 0;

    pool.Enqueue([&]() {
        pret.Release();
        depart.Acquire();
    });

    pret.Acquire();

    auto basse = [&]() { ordre[index++] = -2; };
    auto haute = [&]() { ordre[index++] = 2; };

    if (basseEnPremier) {
        pool.EnqueuePriority(basse, -2);
        pool.EnqueuePriority(haute, 2);
    } else {
        pool.EnqueuePriority(haute, 2);
        pool.EnqueuePriority(basse, -2);
    }

    depart.Release();
    pool.Join();

    bool ok = ordre[0] == 2 && ordre[1] == -2;

    std::printf("%s : obtenu %s puis %s, attendu haute puis basse %s\n",
        basseEnPremier ? "basse soumise en premier" : "haute soumise en premier",
        ordre[0] == 2 ? "haute" : "basse",
        ordre[1] == 2 ? "haute" : "basse",
        ok ? "OK" : "ECHEC");
}

int main()
{
    Tester(true);
    Tester(false);
    return 0;
}