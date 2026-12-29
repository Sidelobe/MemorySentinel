//
//  ╔╦╗┌─┐┌┬┐┌─┐┬─┐┬ ┬  ╔═╗┌─┐┌┐┌┌┬┐┬┌┐┌┌─┐┬
//  ║║║├┤ ││││ │├┬┘└┬┘  ╚═╗├┤ │││ │ ││││├┤ │
//  ╩ ╩└─┘┴ ┴└─┘┴└─ ┴   ╚═╝└─┘┘└┘ ┴ ┴┘└┘└─┘┴─┘
//
//  © 2020-2027 Lorenz Bucher - all rights reserved
//  https://github.com/Sidelobe/MemorySentinel

#pragma once

#include <atomic>
#include <cassert>

// Macro to detect if exceptions are disabled (works on GCC, Clang and MSVC)
#ifndef __has_feature
#define __has_feature(x) 0
#endif
#if !__has_feature(cxx_exceptions) && !defined(__cpp_exceptions) && !defined(__EXCEPTIONS) && !defined(_CPPUNWIND)
  #define SLB_EXCEPTIONS_DISABLED 1
#endif

/**
 * Singleton that hijacks all calls on new, new[], delete and delete[] as well as malloc/free.
 * This is useful to detect whether memory has been allocated in unit tests.
 */
class MemorySentinel {
public:
    enum class TransgressionBehaviour
    {
        LOG,
        THROW_EXCEPTION,
        SILENT,
    };

    /**
     * Returns the MemorySentinel of the calling thread.
     * NOTE: arming is process-wide (allocations on any thread are intercepted), but a transgression
     * is registered in the sentinel of the thread that allocated.
     * Disarming does not wait for events already intercepted on other threads. Stop other threads
     * before changing arming, allocation quota, or transgression behaviour.
     */
    static MemorySentinel& getInstance() noexcept;
    
    static void setArmed(bool value) noexcept;
    static bool isArmed() noexcept;

    static void setTransgressionBehaviour(TransgressionBehaviour b) noexcept { m_transgressionBehaviour.store(b); }
    static TransgressionBehaviour getTransgressionBehaviour() noexcept { return m_transgressionBehaviour.load(); }

    /** Allow deallocations while armed; allocations remain monitored. Defaults to false. */
    static void setAllowDeallocations(bool allow) noexcept { m_allowDeallocations.store(allow); }
    static bool getAllowDeallocations() noexcept { return m_allowDeallocations.load(); }

    /** Number of bytes that may be allocated before a transgression is registered; deallocations do not consume quota. */
    static void setAllocationQuota(int numBytes) noexcept;
    static int getRemainingAllocationQuota() noexcept;

    void registerTransgression() noexcept { m_transgressionOccured.store(true); }
    void clearTransgressions() noexcept { m_transgressionOccured.exchange(false); }
    bool hasTransgressionOccured() const noexcept { return m_transgressionOccured.load(); }
    
    /** NOTE: this clear the transgression upon call */
    bool getAndClearTransgressionsOccured() noexcept;

private:
    MemorySentinel() = default; // Singleton = private ctor
    
    static std::atomic<TransgressionBehaviour> m_transgressionBehaviour;
    static std::atomic<bool> m_allowDeallocations;
    std::atomic<bool> m_transgressionOccured { false };
};


class ScopedMemorySentinel
{
public:
    explicit ScopedMemorySentinel(int allocationQuotaBytes = 0)
    {
        MemorySentinel::setAllocationQuota(allocationQuotaBytes);
        if (allocationQuotaBytes > 0) {
            MemorySentinel::setTransgressionBehaviour(MemorySentinel::TransgressionBehaviour::THROW_EXCEPTION);
        } else {
            MemorySentinel::setTransgressionBehaviour(MemorySentinel::TransgressionBehaviour::LOG);
        }
        auto& sentinel = MemorySentinel::getInstance();
        sentinel.clearTransgressions();
        MemorySentinel::setArmed(true);
    }

    ~ScopedMemorySentinel()
    {
        auto& sentinel = MemorySentinel::getInstance();
        MemorySentinel::setArmed(false);
        if (sentinel.getAndClearTransgressionsOccured() &&
            MemorySentinel::getTransgressionBehaviour() != MemorySentinel::TransgressionBehaviour::THROW_EXCEPTION) {
            
            assert(false && "MemorySentinel was triggered!");
        }
    }

    ScopedMemorySentinel(const ScopedMemorySentinel&) = delete;                   ///< Copy ctor
    ScopedMemorySentinel& operator= (const ScopedMemorySentinel&) = delete;       ///< Copy assignment operator
    ScopedMemorySentinel(ScopedMemorySentinel&&) noexcept = delete;               ///< Move ctor
    ScopedMemorySentinel& operator= (ScopedMemorySentinel&&) noexcept = delete;   ///< Move assignment operator
};
