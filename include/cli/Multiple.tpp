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

#include "Multiple.hpp"


namespace tbaricault::cli
{

    template<typename T>
    const std::string& Multiple<T>::getValueName() const noexcept
    {
        return this->_valueName;
    }

    template<typename T>
    Multiple<T>& Multiple<T>::setValueName(std::string value) noexcept
    {
        this->_valueName = std::move(value);
        return *this;
    }

    template<typename T>
    Multiple<T>& Multiple<T>::setVariadic(bool value) noexcept
    {
        this->_variadic = value;
        return *this;
    }

    template<typename T>
    void Multiple<T>::shortHelp(const Context& context) const
    {
        std::ostream& out = context.getOut();
        out << "    --" << this->_name;
        if (this->_short)
            out << ", -" << this->_short;
        out << " <";
        if (this->_valueName.empty())
            out << "value";
        else
            out << this->_valueName;
        out << ">";
        if (this->_variadic)
            out << "...";
        out << std::endl;
        if (!this->_description.empty())
            out << tbaricault::str::indent(this->_description, 8) << std::endl;
        return;
    }

    template<typename T>
    void Multiple<T>::extract(Context& context)
    {
        BaseArg::extract(context);
        if (context.isEnded())
            throw std::runtime_error("option '" + this->_name + "' requires an argument");
        do
        {
            const std::string& value = context.getArg(context.getCurrent());
            if (this->_variadic && value.front() == '-')
                break;
            try
            {
                this->_value.emplace_back(tbaricault::uniconvert::convert<std::string, T>(value));
            }
            catch (const std::invalid_argument&)
            {
                throw std::runtime_error("invalid value for '" + this->_name + "', given '" + value + "'");
            }
            context.nextArg();
        }
        while (this->_variadic && !context.isEnded());
        return;
    }

    template<typename T>
    void Multiple<T>::reset() noexcept
    {
        BaseArg::reset();
        this->_value.clear();
        return;
    }

}
