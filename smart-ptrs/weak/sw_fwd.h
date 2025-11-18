#pragma once

#include <exception>

class BadWeakPtr : public std::exception {};

class BaseControlBlock;

template <typename T>
class SharedPtr;

template <typename T>
class WeakPtr;
