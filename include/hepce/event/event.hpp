////////////////////////////////////////////////////////////////////////////////
// File: event.hpp                                                            //
// Project: hep-ce                                                            //
// Created Date: 2025-04-17                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-21                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2025-2026 Syndemics Lab at Boston Medical Center             //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_EVENT_EVENT_HPP_
#define HEPCE_EVENT_EVENT_HPP_

#include <memory>
#include <string>
#include <vector>

#include <hepce/data/inputs.hpp>
#include <hepce/model/sampler.hpp>
#include <hepce/people/person.hpp>

namespace hepce {
namespace event {
/// Base interface for a discrete simulation event.
class Event {
public:
    /// Destroys the event.
    virtual ~Event() = default;
    Event(const Event &) = delete;
    Event &operator=(const Event &) = delete;
    /// Creates an independent copy of the event.
    virtual std::unique_ptr<Event> clone() const = 0;

    /// Reports whether the event can execute for a person in the current state.
    virtual bool ValidExecute(const people::Person &person) const = 0;
    /// Applies the event to a person using the supplied sampler.
    virtual void Execute(people::Person &person,
                         const model::Sampler &sampler) = 0;

protected:
    Event() = default;
};

using EventList = std::vector<std::unique_ptr<Event>>;
} // namespace event
} // namespace hepce

#endif // HEPCE_EVENT_EVENT_HPP_