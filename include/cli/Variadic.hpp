/*
 * Copyright (c) 2026-present Thomas Baricault
 *
 * SPDX-License-Identifier: MIT
 */


#pragma once


#include <cstddef>
#include <limits>

#include "ValueArg.hpp"


namespace tbaricault::cli
{

    /**
     * @brief CLI variadic positional argument
     * 
     * @tparam T Value type
     */
    template<typename T>
    class Variadic final
        : public ValueArg<Variadic<T>, std::vector<T>>
    {

        public:

            /**
             * @brief Default constructor
             */
            Variadic() noexcept = default;

            /**
             * @brief Copy constructor
             * 
             * @param other Argument to copy
             */
            Variadic(const Variadic& other) = default;

            /**
             * @brief Move constructor
             * 
             * @param other Argument to move
             */
            Variadic(Variadic&& other) noexcept = default;

            /**
             * @brief Destructor
             */
            virtual ~Variadic() noexcept = default;

            /**
             * @brief Copy assignment operator
             * 
             * @param other Argument to copy
             * 
             * @return Reference to this argument
             */
            Variadic& operator=(const Variadic& other) = default;

            /**
             * @brief Move assignment operator
             * 
             * @param other Argument to move
             * 
             * @return Reference to this argument
             */
            Variadic& operator=(Variadic&& other) noexcept = default;

            /**
             * @brief Returns the command line representation of the argument
             */
            virtual operator std::string() const override;

            /**
             * @brief Returns the minimum number of values of the argument
             * 
             * @return Minimum number of values
             */
            std::size_t getMinValues() const noexcept;

            /**
             * @brief Returns the maximum number of values of the argument
             * 
             * @return Maximum number of values
             */
            std::size_t getMaxValues() const noexcept;

            /**
             * @brief Sets the minimum number of values of the argument
             * 
             * @param value Minimum number of values
             * 
             * @return Reference to this argument
             */
            Variadic& setMinValues(std::size_t value) noexcept;

            /**
             * @brief Sets the maximum number of values of the argument
             * 
             * @param value Maximum number of values
             * 
             * @return Reference to this argument
             */
            Variadic& setMaxValues(std::size_t value) noexcept;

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


        private:

            /**
             * @brief Minimum number of values
             */
            std::size_t _minValues = 0;

            /**
             * @brief Maximum number of values
             */
            std::size_t _maxValues = std::numeric_limits<std::size_t>::max();

    };

}


#include "Variadic.tpp"
