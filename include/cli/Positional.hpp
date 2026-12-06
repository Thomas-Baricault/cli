/*
 * Copyright (c) 2026-present Thomas Baricault
 *
 * SPDX-License-Identifier: MIT
 */


#pragma once


#include "DefaultedArg.hpp"


namespace tbaricault::cli
{

    /**
     * @brief CLI positional argument
     * 
     * @tparam T Value type
     */
    template<typename T>
    class Positional final
        : public DefaultedArg<Positional<T>, T>
    {

        public:

            /**
             * @brief Default constructor
             */
            Positional() noexcept = default;

            /**
             * @brief Copy constructor
             * 
             * @param other Argument to copy
             */
            Positional(const Positional& other) = default;

            /**
             * @brief Move constructor
             * 
             * @param other Argument to move
             */
            Positional(Positional&& other) noexcept = default;

            /**
             * @brief Destructor
             */
            virtual ~Positional() noexcept = default;

            /**
             * @brief Copy assignment operator
             * 
             * @param other Argument to copy
             * 
             * @return Reference to this argument
             */
            Positional& operator=(const Positional& other) = default;

            /**
             * @brief Move assignment operator
             * 
             * @param other Argument to move
             * 
             * @return Reference to this argument
             */
            Positional& operator=(Positional&& other) noexcept = default;

            /**
             * @brief Returns the command line representation of the argument
             */
            virtual operator std::string() const override;

            /**
             * @brief Parse and extract arg from context
             * 
             * @param context Context to parse
             * 
             * @throws std::runtime_error If parsing failed
             * 
             * @warning This function will always throw for command, use `parse` instead
             */
            virtual void extract(Context& context) override;

            /**
             * @brief Check whether the argument was correctly extracted
             * 
             * @throws std::runtime_error If extraction contains errors
             */
            virtual void check() const override;

            /**
             * @brief Prints the argument short help
             * 
             * @param context Context to print in
             */
            virtual void shortHelp(const Context& context) const override;

    };

}


#include "Positional.tpp"
