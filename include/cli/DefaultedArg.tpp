/*
 * Copyright (c) 2026-present Thomas Baricault
 *
 * SPDX-License-Identifier: MIT
 */


#pragma once


#include "DefaultedArg.hpp"


namespace tbaricault::cli
{

    template<typename This, typename T>
    const T& DefaultedArg<This, T>::getValue() const noexcept
    {
        if (this->_invoked)
            return this->_value;
        else
            return this->_default;
    }

    template<typename This, typename T>
    This& DefaultedArg<This, T>::setDefault(T value) noexcept
    {
        this->_defaulted = true;
        this->_default = std::move(value);
        return static_cast<This&>(*this);
    }

    template<typename This, typename T>
    void DefaultedArg<This, T>::check() const
    {
        if (!this->_invoked && !this->_defaulted)
            throw std::runtime_error("missing value for '" + this->getName() + "'");
        return;
    }

}
