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

#include "Variadic.hpp"


namespace tbaricault::cli
{

    template<typename T>
    Variadic<T>::operator std::string() const
    {
        if (!this->_invoked)
            return "";
        std::string result;
        bool first = true;
        for (const auto& value : this->_value)
        {
            if (!first)
                result += ' ';
            result += escape(tbaricault::uniconvert::convert<T, std::string>(value));
            first = false;
        }
        return result;
    }

    template<typename T>
    std::size_t Variadic<T>::getMinValues() const noexcept
    {
        return this->_minValues;
    }

    template<typename T>
    std::size_t Variadic<T>::getMaxValues() const noexcept
    {
        return this->_maxValues;
    }

    template<typename T>
    Variadic<T>& Variadic<T>::setMinValues(std::size_t value) noexcept
    {
        this->_minValues = value;
        return *this;
    }

    template<typename T>
    Variadic<T>& Variadic<T>::setMaxValues(std::size_t value) noexcept
    {
        this->_maxValues = value;
        return *this;
    }

    template<typename T>
    void Variadic<T>::extract(Context& context)
    {
        BaseArg::extract(context);
        bool ignore = false;
        while (!context.isEnded())
        {
            const std::string& value = context.getCurrent();
            if (!ignore && value == "--")
            {
                ignore = true;
                context.nextArg();
                continue;
            }
            if (!ignore && value.front() == '-')
                break;
            try
            {
                this->_value.emplace_back(tbaricault::uniconvert::convert<std::string, T>(value));
                context.nextArg();
            }
            catch (const std::invalid_argument&)
            {
                throw std::runtime_error("invalid value for '" + this->_name + "', given '" + value + "'");
            }
        }
        return;
    }

    template<typename T>
    void Variadic<T>::check() const
    {
        if (this->_value.size() < this->_minValues)
            throw std::runtime_error("too few values provided to '" + this->getName() + "'");
        if (this->_value.size() > this->_maxValues)
            throw std::runtime_error("too many values provided to '" + this->getName() + "'");
        return;
    }

    template<typename T>
    void Variadic<T>::shortHelp(const Context& context) const
    {
        std::ostream& out = context.getOut();
        out << "    " << this->_name << "...";
        if (this->_minValues > 0 || this->_maxValues < std::numeric_limits<std::size_t>::max())
        {
            out << " (" << tbaricault::uniconvert::convert<std::size_t, std::string>(this->_minValues) << "..";
            if (this->_maxValues == std::numeric_limits<std::size_t>::max())
                out << '*';
            else
                out << tbaricault::uniconvert::convert<std::size_t, std::string>(this->_maxValues);
            out << ")";
        }
        out << std::endl;
        if (!this->_description.empty())
            out << tbaricault::str::indent(this->_description, 8) << std::endl;
        return;
    }

}
