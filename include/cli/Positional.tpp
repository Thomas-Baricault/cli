/*
 * Copyright (c) 2026-present Thomas Baricault
 *
 * SPDX-License-Identifier: MIT
 */


#pragma once


#include <ostream>
#include <stdexcept>

#include <tbaricault/str.hpp>
#include <tbaricault/uniconvert.hpp>

#include "Positional.hpp"
#include "utils.hpp"


namespace tbaricault::cli
{

    template<typename T>
    Positional<T>::operator std::string() const
    {
        if (!this->_invoked)
            return "";
        return escape(tbaricault::uniconvert::convert<T, std::string>(this->_value));
    }

    template<typename T>
    void Positional<T>::extract(Context& context)
    {
        BaseArg::extract(context);
        const std::string& value = context.getArg(context.getCurrent());
        try
        {
            this->_value = tbaricault::uniconvert::convert<std::string, T>(value);
        }
        catch (const std::invalid_argument&)
        {
            throw std::runtime_error("invalid value for '" + this->_name + "', given '" + value + "'");
        }
        context.nextArg();
        return;
    }

    template<typename T>
    void Positional<T>::check() const
    {
        if (!this->_invoked)
            throw std::runtime_error("missing value for '" + this->getName() + "'");
        return;
    }

    template<typename T>
    void Positional<T>::shortHelp(const Context& context) const
    {
        std::ostream& out = context.getOut();
        out << "    " << this->_name;
        if (this->_defaulted)
            out << '=' << escape(tbaricault::uniconvert::convert<T, std::string>(this->_default));
        out << std::endl;
        if (!this->_description.empty())
            out << tbaricault::str::indent(this->_description, 8) << std::endl;
        return;
    }

}
