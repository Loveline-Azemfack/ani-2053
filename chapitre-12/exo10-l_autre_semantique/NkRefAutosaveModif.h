#pragma once

class NkRefAutosaveModif
{
public:
    explicit NkRefAutosaveModif(float interval)
        : m_interval(interval), m_elapsed(0.0f), m_changed(false)
    {
    }

    void Touch()
    {
        m_changed = true;
        m_elapsed = 0.0f;
    }

    bool Tick(float dt)
    {
        if (dt > 0.0f)
            m_elapsed += dt;

        return m_changed && m_elapsed >= m_interval;
    }

    void Saved()
    {
        m_changed = false;
        m_elapsed = 0.0f;
    }

private:
    float m_interval;
    float m_elapsed;
    bool m_changed;
};