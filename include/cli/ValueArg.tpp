/*
 * Copyright (c) 2026-present Thomas Baricault
 *
 * SPDX-License-Identifier: MIT
 */


#pragma once


#include "ValueArg.hpp"


namespace tbaricault::cli
{

    template<typename This, typename T>
    ValueArg<This, T>::operator const T&() const noexcept
    {
        return this->getValue();
    }

    template<typename This, typename T>
    const T& ValueArg<This, T>::getValue() const noexcept
    {
        return this->_value;
    }

    template<typename This, typename T>
    This& ValueArg<This, T>::setValue(T value) noexcept
    {
        this->_invoked = true;
        this->_value = std::move(value);
        return static_cast<This&>(*this);
    }

    template<typename This, typename T>
    void ValueArg<This, T>::reset() noexcept
    {
        this->_invoked = false;
        this->_value = T{};
        return;
    }

}
