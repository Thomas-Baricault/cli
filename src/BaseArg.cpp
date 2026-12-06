/*
 * Copyright (c) 2026-present Thomas Baricault
 *
 * SPDX-License-Identifier: MIT
 */


#include <stdexcept>

#include "cli/BaseArg.hpp"


namespace tbaricault::cli
{

    bool BaseArg::isInvoked() const noexcept
    {
        return this->_invoked;
    }

    bool BaseArg::isRepeatable() const noexcept
    {
        return this->_repeatable;
    }

    const std::string& BaseArg::getName() const noexcept
    {
        return this->_name;
    }

    const std::string& BaseArg::getDescription() const noexcept
    {
        return this->_description;
    }

    void BaseArg::extract(Context&)
    {
        if (this->_invoked && !this->_repeatable)
            throw std::runtime_error("option '" + this->_name + "' cannot be invoked twice");
        this->_invoked = true;
        return;
    }

    void BaseArg::check() const
    {
        return;
    }

}
