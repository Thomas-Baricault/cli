/*
 * Copyright (c) 2026-present Thomas Baricault
 *
 * SPDX-License-Identifier: MIT
 */


#include <ostream>

#include <tbaricault/str.hpp>

#include "cli/Flag.hpp"


namespace tbaricault::cli
{

    Flag::operator std::string() const
    {
        if (!this->_invoked)
            return "";
        return this->_short
            ? std::string("-") + this->_short
            : std::string("--") + this->_name;
    }

    void Flag::extract(Context& context)
    {
        BaseArg::extract(context);
        context.nextArg();
        this->_value = true;
        return;
    }

    void Flag::shortHelp(const Context& context) const
    {
        std::ostream& out = context.getOut();
        out << "    --" << this->_name;
        if (this->_short)
            out << ", -" << this->_short;
        out << std::endl;
        if (!this->_description.empty())
            out << tbaricault::str::indent(this->_description, 8) << std::endl;
        return;
    }

}
