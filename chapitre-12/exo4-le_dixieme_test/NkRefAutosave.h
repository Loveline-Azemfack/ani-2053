#pragma once

#include "NKCore/NkTypes.h"
#include "NKContainers/String/NkString.h"

namespace nkref
{
    class NkRefAutosave
    {
    public:
        explicit NkRefAutosave(nkentseu::float32 intervalSeconds)
            : m_interval(intervalSeconds > 0.0f ? intervalSeconds : 0.0f),
              m_elapsed(0.0f),
              m_changed(false)
        {
        }

        void Touch()
        {
            m_changed = true;
        }

        bool Tick(nkentseu::float32 dt)
        {
            if (dt > 0.0f)
            {
                m_elapsed += dt;
            }

            return m_changed && m_elapsed >= m_interval;
        }

        void Saved()
        {
            m_changed = false;
            m_elapsed = 0.0f;
        }

        static nkentseu::NkString BackupPath(
            const nkentseu::NkString& documentPath)
        {
            if (documentPath.Empty())
            {
                return nkentseu::NkString(
                    "planche-sans-nom.nkref.auto");
            }

            nkentseu::NkString backupPath(documentPath);
            backupPath.Append(".auto");

            return backupPath;
        }

    private:
        nkentseu::float32 m_interval;
        nkentseu::float32 m_elapsed;
        bool m_changed;
    };
}