#pragma once

#include <algorithm>
#include <stack>
#include <string>
#include <utility>
#include <memory>
#include <optional>

class Editor {
public:
    Editor() : cursor_(0) {
    }

    const std::string& GetText() const {
        return buffer_;
    }

    void Type(char c) {
        ExecuteCommand(
            static_cast<std::unique_ptr<Command>>(std::make_unique<TypeCommand>(*this, c)));
    }

    void ShiftLeft() {
        ExecuteCommand(
            static_cast<std::unique_ptr<Command>>(std::make_unique<ShiftLeftCommand>(*this)));
    }

    void ShiftRight() {
        ExecuteCommand(
            static_cast<std::unique_ptr<Command>>(std::make_unique<ShiftRightCommand>(*this)));
    }

    void Backspace() {
        ExecuteCommand(
            static_cast<std::unique_ptr<Command>>(std::make_unique<BackspaceCommand>(*this)));
    }

    void Undo() {
        if (undo_.empty()) {
            return;
        }
        std::unique_ptr<Command> undo_command =
            static_cast<std::unique_ptr<Command>>(std::move(undo_.top()));
        undo_.pop();
        undo_command->Undo();
        redo_.push(std::move(undo_command));
    }

    void Redo() {
        if (redo_.empty()) {
            return;
        }
        std::unique_ptr<Command> redo_command = std::move(redo_.top());
        redo_.pop();
        redo_command->Execute();
        undo_.push(std::move(redo_command));
    }

private:
    class Command {
    public:
        virtual bool Execute() = 0;
        virtual void Undo() = 0;
        virtual ~Command() {
        }
    };

    class TypeCommand : public Command {
    public:
        TypeCommand(Editor& editor, char c) : editor_(editor), c_(c), cursor_(editor_.cursor_) {
        }
        bool Execute() override {
            editor_.buffer_.insert(editor_.cursor_, 1, c_);
            ++editor_.cursor_;
            return 1;
        }
        void Undo() override {
            editor_.buffer_.erase(cursor_, 1);
            editor_.cursor_ = cursor_;
        }

    private:
        Editor& editor_;
        char c_;
        size_t cursor_;
    };

    class ShiftLeftCommand : public Command {
    public:
        ShiftLeftCommand(Editor& editor) : editor_(editor), cursor_(editor_.cursor_) {
        }
        bool Execute() override {
            if (editor_.cursor_ > 0) {
                --editor_.cursor_;
                return 1;
            }
            return 0;
        }
        void Undo() override {
            editor_.cursor_ = cursor_;
        }

    private:
        Editor& editor_;
        size_t cursor_;
    };

    class ShiftRightCommand : public Command {
    public:
        ShiftRightCommand(Editor& editor) : editor_(editor), cursor_(editor_.cursor_) {
        }
        bool Execute() override {
            if (editor_.cursor_ < editor_.buffer_.size()) {
                ++editor_.cursor_;
                return 1;
            }
            return 0;
        }
        void Undo() override {
            editor_.cursor_ = cursor_;
        }

    private:
        Editor& editor_;
        size_t cursor_;
    };

    class BackspaceCommand : public Command {
    public:
        BackspaceCommand(Editor& editor) : editor_(editor), cursor_(editor_.cursor_), c_() {
        }
        bool Execute() override {
            if (editor_.cursor_ == 0) {
                return 0;
            }
            c_ = editor_.buffer_[--editor_.cursor_];
            editor_.buffer_.erase(editor_.cursor_, 1);
            return 1;
        }
        void Undo() override {
            if (!c_.has_value()) {
                return;
            }
            editor_.buffer_.insert(cursor_ - 1, 1, c_.value());
            editor_.cursor_ = cursor_;
        }

    private:
        Editor& editor_;
        size_t cursor_;
        std::optional<char> c_;
    };

    void ExecuteCommand(std::unique_ptr<Command> cmd) {
        if (cmd->Execute()) {
            undo_.push(std::move(cmd));

            while (!redo_.empty()) {
                redo_.pop();
            }
        }
    }

    std::string buffer_;
    size_t cursor_;
    std::stack<std::unique_ptr<Command>> undo_;
    std::stack<std::unique_ptr<Command>> redo_;
};
