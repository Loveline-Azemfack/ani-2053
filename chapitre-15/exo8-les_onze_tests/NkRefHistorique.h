#pragma once

#include "NkRef/NkRefBoard.h"

namespace nkref {

class NkRefHistorique {
private:
    struct Instantane {
        NkVector<NkRefItem> items;
        int32 active;

        explicit Instantane(const NkRefBoard &planche)
            : items(planche.items),
              active(planche.active) {
        }
    };

    NkVector<Instantane> mPasses;
    NkVector<Instantane> mFuturs;

    usize mProfondeurMax;
    uint32 mGesteCourant;
    bool mGesteOuvert;

    void LimiterHistorique() {
        while (mPasses.Size() > mProfondeurMax) {
            mPasses.Erase(mPasses.Begin());
        }
    }

    void Restaurer(NkRefBoard &planche, const Instantane &instantane) {
        planche.items = instantane.items;
        planche.active = instantane.active;
    }

public:
    explicit NkRefHistorique(usize profondeurMax = 50)
        : mProfondeurMax(profondeurMax),
          mGesteCourant(0),
          mGesteOuvert(false) {
    }

    void Avant(const NkRefBoard &planche, uint32 geste) {
        if (geste != 0 &&
            mGesteOuvert &&
            mGesteCourant == geste) {
            return;
        }

        mPasses.PushBack(Instantane(planche));
        LimiterHistorique();

        mFuturs.Clear();

        mGesteCourant = geste;
        mGesteOuvert = (geste != 0);
    }

    void FinDuGeste() {
        mGesteCourant = 0;
        mGesteOuvert = false;
    }

    bool PeutAnnuler() const {
        return !mPasses.IsEmpty();
    }

    bool PeutRefaire() const {
        return !mFuturs.IsEmpty();
    }

    bool Annuler(NkRefBoard &planche) {
        if (!PeutAnnuler()) {
            return false;
        }

        mFuturs.PushBack(Instantane(planche));

        Restaurer(planche, mPasses.Back());
        mPasses.PopBack();

        FinDuGeste();

        return true;
    }

    bool Refaire(NkRefBoard &planche) {
        if (!PeutRefaire()) {
            return false;
        }

        mPasses.PushBack(Instantane(planche));
        LimiterHistorique();

        Restaurer(planche, mFuturs.Back());
        mFuturs.PopBack();

        FinDuGeste();

        return true;
    }

    void Vider() {
        mPasses.Clear();
        mFuturs.Clear();
        FinDuGeste();
    }
};

}