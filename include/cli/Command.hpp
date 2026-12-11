/*
 * Copyright (c) 2026-present Thomas Baricault
 *
 * SPDX-License-Identifier: MIT
 */


#pragma once


#include <concepts>
#include <memory>
#include <set>
#include <string>
#include <unordered_map>

#include "Arg.hpp"
#include "Context.hpp"
#include "ShortedArg.hpp"


namespace tbaricault::cli
{

    /**
     * @brief CLI command argument
     */
    class Command final
        : public Arg<Command>
        , public ShortedArg<Command>
    {

        public:

            /**
             * @brief Error throwed when parsing failed
             */
            class ParsingError final
                : public std::exception
            {

                public:

                    /**
                     * @brief Constructs an error
                     * 
                     * @param command Command in error
                     * @param message Error message
                     */
                    ParsingError(const Command& command, std::string message);

                    /**
                     * @brief Returns the command in error
                     * 
                     * @return Command
                     */
                    const Command& getCommand() const noexcept;

                    /**
                     * @brief Returns the error message
                     * 
                     * @return The error message
                     */
                    const char* what() const noexcept override;


                private:

                    /**
                     * @brief Command in error
                     */
                    const Command& _command;

                    /**
                     * @brief Error message
                     */
                    std::string _message;

            };


            /**
             * @brief Command callback
             */
            using Callback = int (*)(const Context&, const Command&);


            /**
             * @brief Default constructor
             */
            Command(bool useDefaultHelp = true);

            /**
             * @brief Copy constructor
             * 
             * @param other Command to copy
             */
            Command(const Command& other);

            /**
             * @brief Move constructor
             * 
             * @param other Command to move
             */
            Command(Command&& other) noexcept;

            /**
             * @brief Destructor
             */
            virtual ~Command() noexcept = default;

            /**
             * @brief Copy assignment operator
             * 
             * @param other Command to copy
             * 
             * @return Reference to this command
             */
            Command& operator=(const Command& other);

            /**
             * @brief Move assignment operator
             * 
             * @param other Command to move
             * 
             * @return Reference to this command
             */
            Command& operator=(Command&& other) noexcept;

            /**
             * @brief Returns the command line corresponding to the command state
             */
            virtual operator std::string() const override;

            /**
             * @brief Returns whether the command use the default help message
             * 
             * @return `true` if use the default help message, `false` otherwise
             */
            bool isUsingDefaultHelp() const noexcept;

            /**
             * @brief Returns the command prefix
             * 
             * @return Prefix
             */
            std::string getPrefix() const;

            /**
             * @brief Returns the command full path
             * 
             * @return Full path
             */
            std::string getFullPath() const;

            /**
             * @brief Returns the command callback
             * 
             * @return Callback
             */
            Callback getCallback() const noexcept;

            /**
             * @brief Returns the command data pointer
             * 
             * @tparam T Data type
             * 
             * @return Data pointer
             */
            template<typename T = void>
            T* getData() const noexcept;

            /**
             * @brief Returns the argument associated to a name
             * 
             * @tparam T Argument type
             * 
             * @param name Argument name
             * 
             * @return Argument
             * 
             * @throws std::invalid_argument If argument cannot be retrieved
             */
            template<std::derived_from<BaseArg> T = BaseArg>
            const T& getArg(const std::string& name) const;

            /**
             * @brief Returns the argument associated to a name
             * 
             * @tparam T Argument type
             * 
             * @param name Argument name
             * 
             * @return Argument
             * 
             * @throws std::invalid_argument If argument cannot be retrieved
             */
            template<std::derived_from<BaseArg> T = BaseArg>
            T& getArg(const std::string& name);

            /**
             * @brief Sets the command callback
             * 
             * @param value Callback
             * 
             * @return Reference to this command
             */
            Command& setCallback(Callback value);

            /**
             * @brief Sets the command data pointer
             * 
             * @tparam T Data type
             * 
             * @param value Data pointer
             * 
             * @return Reference to this command
             */
            template<typename T = void>
            Command& setData(T* value);

            /**
             * @brief Adds an argument
             * 
             * @tparam T Argument type
             * 
             * @param arg Argument to add
             * 
             * @return Reference to this command
             * 
             * @throws std::invalid_argument If argument conflicts with current command state
             */
            template<std::derived_from<BaseArg> T>
            Command& add(const Arg<T>& arg);

            /**
             * @brief Reset the command
             */
            virtual void reset() noexcept override;

            /**
             * @brief Parse command from context
             * 
             * @param context Context to parse
             * 
             * @return Command to execute
             * 
             * @throws ParsingError If parsing failed
             */
            Command& parse(Context& context);

            /**
             * @brief Prints help message to context
             * 
             * @param context Context to print in
             */
            void help(const Context& context);

            /**
             * @brief Prints the command short help
             * 
             * @param context Context to print in
             */
            virtual void shortHelp(const Context& context) const override;


        private:

            /**
             * @brief Command parent
             */
            Command* _parent = nullptr;

            /**
             * @brief Command callback
             */
            Callback _callback = nullptr;

            /**
             * @brief Data pointer
             */
            void* _data = nullptr;

            /**
             * @brief Argument short names
             */
            std::unordered_map<char, std::string> _shorts;

        public:
            /**
             * @brief Arguments
             */
            std::unordered_map<std::string, std::unique_ptr<BaseArg>> _args;
        private:
            /**
             * @brief Subcommands names
             */
            std::set<std::string> _subcommands;

            /**
             * @brief Positional argument names
             */
            std::vector<std::string> _positionals;

            /**
             * @brief Optional argument names
             */
            std::set<std::string> _optionals;

            /**
             * @brief Whether the command use the default help message
             */
            bool _useDefaultHelp;


            /**
             * @brief Resets subcommands parent
             */
            void _resetSubcommandsParent() noexcept;

    };

}


#include "Command.tpp"
