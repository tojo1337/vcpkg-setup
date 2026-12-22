#pragma once

#include <string>
#include <iostream>
#include <boost/statechart/event.hpp>
#include <boost/statechart/simple_state.hpp>
#include <boost/statechart/state_machine.hpp>
#include <boost/statechart/custom_reaction.hpp>

namespace state_mahine
{
    namespace chart = boost::statechart;
    namespace mpl = boost::mpl;

    class ivalue_extractor
    {
    public:
        virtual std::string get_current_value() = 0;
    };

    struct HappyState;
    struct SadState;
    struct IdleState;

    struct praisedEvt : public chart::event<praisedEvt>
    {
        praisedEvt(std::string type = "") : entry_type(type) {};
        std::string entry_type;
    };
    struct humiliatedEvt : public chart::event<humiliatedEvt>
    {
    };
    struct normalLifeEvt : public chart::event<normalLifeEvt>
    {
    };

    struct Machine : public chart::state_machine<Machine, IdleState>, public ivalue_extractor
    {
        std::string current_mood = "idle";
        std::string get_current_value() override
        {
            return outermost_context().current_mood;
        }
    };

    struct HappyState : public chart::simple_state<HappyState, Machine>
    {
        HappyState() { std::cout << "Entered happy state\n"; }
        ~HappyState() { std::cout << "Leaving happy state\n"; }

        typedef chart::custom_reaction<humiliatedEvt> reactions;

        chart::result react(const humiliatedEvt &)
        {
            outermost_context().current_mood = "sad";
            return transit<SadState>();
        }
    };

    struct SadState : public chart::simple_state<SadState, Machine>
    {
        SadState() { std::cout << "Entered sad state\n"; }
        ~SadState() { std::cout << "Leaving sad state\n"; }

        typedef chart::custom_reaction<praisedEvt> reactions;

        chart::result react(const praisedEvt &evt)
        {
            outermost_context().current_mood = evt.entry_type.empty() ? "happy" : evt.entry_type;
            return transit<HappyState>();
        }
    };

    struct IdleState : public chart::simple_state<IdleState, Machine>
    {
        IdleState() { std::cout << "Entered idle state\n"; }
        ~IdleState() { std::cout << "Leaving idle state\n"; }

        typedef mpl::list<
            chart::custom_reaction<praisedEvt>,
            chart::custom_reaction<humiliatedEvt>>
            reactions;

        chart::result react(const praisedEvt &evt)
        {
            outermost_context().current_mood = evt.entry_type.empty() ? "happy" : evt.entry_type;
            return transit<HappyState>();
        }

        chart::result react(const humiliatedEvt &)
        {
            outermost_context().current_mood = "sad";
            return transit<SadState>();
        }
    };
}