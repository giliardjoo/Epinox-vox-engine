#pragma once
#include <juce_core/juce_core.h>

// Small step log written to %TEMP%\EPINOX_VOX_log.txt (Windows) to find out where a host session stops.
namespace epinox::diag
{
    inline void log (const juce::String& message)
    {
        try
        {
            static juce::CriticalSection lock;
            const juce::ScopedLock sl (lock);
            auto f = juce::File::getSpecialLocation (juce::File::tempDirectory).getChildFile ("EPINOX_VOX_log.txt");

            if (f.getSize() > 300000)
                f.deleteFile();

            f.appendText (juce::Time::getCurrentTime().toString (true, true, true, true) + "  "
                              + juce::String::toHexString (static_cast<juce::int64> (reinterpret_cast<juce::pointer_sized_int> (juce::Thread::getCurrentThreadId())))
                              + "  " + message + "\n");
        }
        catch (...) {}
    }

    inline void crashHandler (void*)
    {
        log ("CRASH. Stack:\n" + juce::SystemStats::getStackBacktrace());
    }

    inline void installCrashHandler()
    {
       #if JUCE_WINDOWS
        static bool done = false;

        if (! done)
        {
            done = true;
            juce::SystemStats::setApplicationCrashHandler (crashHandler);
        }
       #endif
    }
}
