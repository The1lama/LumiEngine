#pragma once

#include <functional>
#include <utility>
#include <vector>

namespace LumiCore::Utility::Function
{
  /**
   * Create a event system
   *
   * @ typename... Args: The data type we want to use for when we are calling Notify(Args... args).
   * When instanciate the class it can be <>; <float>; <int, float, ...>
   * Example:
   * EventSystem<> event; // This would not use any parameter arguments in the Notify();
   * EventSystem<float> floatEvent; // This would use the float parameter in the Nofify(float);
   * EventSystem<int, std::string, ...> multiparamEvent; // This would send the amount of arguments in the Nofify(int,
   * std::string, ...);
   */
  template <typename... Args>
  class EventSystem
  {

  public:
    EventSystem() = default;
    virtual ~EventSystem() = default;

    /**
     * Attaches a observer to the event system
     *
     * @ Callable&& function: The function/Lambda that will be called when notify is called
     *
     * @ Return: index number in list it is in
     */
    template <typename Callable>
    unsigned int Attach(Callable&& function)
    {
      const unsigned int id = ++m_nextEventId;
      m_observers.push_back({id, std::forward<Callable>(function), false});
      return id;
    }

    /**
     * Removes a observer on the event system
     *
     * @ unsigned int Index: The Index that we got from when we attached the observer function
     *
     * @ Return: id number in list
     */
    template <typename Callable>
    void Deatach(const unsigned int index)
    {
      if (m_pendingNotify) m_pendingRemoveCallbacks.emplace_back(index);
      else RemoveObserver(index);
    }

    /**
     * Remove all the observers from the list
     */
    void Clear()
    {
      m_observers.clear();
    }

    /**
     * Will call all the observers that are subscribed to the event
     *
     * Args... args: Input any arguments if there was any, could be 0-n amount
     */
    virtual void Notify(Args... args)
    {
      // We reverse the observer list so that any newly added callbacks functions gets run next time
      const int observerLenght = m_observers.size();
      if (observerLenght <= 0) return;

      for (int i = observerLenght - 1; i >= 0; --i)
      {
        Observer observer = m_observers[i];
        if (!observer.PendingOrRemoved && observer.Callback) observer.Callback(args...);
      }

      RemovePendingObservers();
    }

  private:
    struct Observer
    {
      unsigned int Id;
      std::function<void(Args...)> Callback;
      bool PendingOrRemoved{false};
    };

    // Only remove observer if the index is equal to the observers id
    void RemoveObserver(unsigned int index)
    {
      std::erase_if(m_observers, [index](const Observer observer) { return observer.Id == index; });
    }

    // Removes all the observers that are waiting for removal as we cant really do that while in notifying state
    void RemovePendingObservers()
    {
      for (auto observer : m_pendingRemoveCallbacks)
      {
        RemoveObserver(observer);
      }
      m_pendingRemoveCallbacks.clear();
    }

    // Stores all the callbacks that is going to disappear.
    // We are only having this list if the callbacks are happening
    // when we are looping through the notify vector.
    std::vector<unsigned int> m_pendingRemoveCallbacks;

    // a check to see if we are currently notifying observers
    bool m_pendingNotify;

    unsigned int m_nextEventId{0};
    // std::function is a type that we can store, copy and invoke functions in.
    // Here we are storing all the observers for this event system, that we will
    // be calling later with Notify();
    std::vector<Observer> m_observers;
  };


} // namespace LumiCore::Utility::Function
