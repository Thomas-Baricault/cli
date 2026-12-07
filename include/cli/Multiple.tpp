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
#include "utils.hpp"


namespace tbaricault::cli
{

    template<typename T>
    Multiple<T>::operator std::string() const
    {
        if (!this->_invoked)
            return "";
        std::string result;
        std::string prefix = this->_short
            ? std::string("-") + this->_short
            : std::string("--") + this->_name;
        bool first = true;
        for (const auto& value : this->_value)
        {
            if (!first)
                result += ' ';
            if (first || !this->_variadic)
                result += prefix + ' ';
            result += escape(tbaricault::uniconvert::convert<T, std::string>(value));
            first = false;
        }
        return result;
    }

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
    void Multiple<T>::extract(Context& context)
    {
        BaseArg::extract(context);
        bool ignore = false;
        bool found = false;
        context.nextArg();
        while (!context.isEnded())
        {
            const std::string& value = context.getCurrent();
            if (!ignore && value == "--")
            {
                ignore = true;
                context.nextArg();
                continue;
            }
            if (!ignore && this->_variadic && value.front() == '-')
                break;
            try
            {
                this->_value.emplace_back(tbaricault::uniconvert::convert<std::string, T>(value));
                found = true;
                context.nextArg();
            }
            catch (const std::invalid_argument&)
            {
                throw std::runtime_error("invalid value for '" + this->_name + "', given '" + value + "'");
            }
            if (!this->_variadic)
                break;
        }
        if (!found)
            throw std::runtime_error("option '" + this->_name + "' requires an argument");
        return;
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

}
