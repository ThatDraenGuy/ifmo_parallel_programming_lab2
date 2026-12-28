#pragma once

#include <mutex>
#include <optional>
#include <shared_mutex>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

struct Circle {
  int r, x, y;
};

struct FigureSet {
  std::vector<std::string> figures;
};

struct CalcResult {
  double result, ms;
};


template <class T>
class WriteLock
{
  public:
  WriteLock(std::shared_mutex& mtx, const T& value)
      : guard(mtx)
      , value(value)
  {
  }

  T& operator*() const
  {
    return value;
  }
  T* operator->() const
  {
    return value;
  }

  WriteLock(const WriteLock&)            = delete;
  WriteLock& operator=(const WriteLock&) = delete;
  WriteLock(WriteLock&& other) noexcept
      : guard(std::move(other.guard))
      , value(std::move(other.value))
  {
  }
  WriteLock& operator=(WriteLock&& other)
  {
    if (this != other) {
      guard = std::move(other.guard);
      value = std::move(other.value);
    }
    return *this;
  }

  private:
  std::unique_lock<std::shared_mutex> guard;
  const T& value;
};

template <class T>
class ReadLock
{
  public:
  ReadLock(std::shared_mutex& mtx, const T& value)
      : guard(mtx)
      , value(value)
  {
  }

  const T& operator*() const
  {
    return value;
  }
  const T* operator->() const
  {
    return value;
  }

  ReadLock(const ReadLock&)            = delete;
  ReadLock& operator=(const ReadLock&) = delete;
  ReadLock(ReadLock&& other) noexcept
      : guard(std::move(other.guard))
      , value(std::move(other.value))
  {
  }
  ReadLock& operator=(ReadLock&& other)
  {
    if (this != other) {
      guard = std::move(other.guard);
      value = std::move(other.value);
    }
    return *this;
  }

  private:
  std::shared_lock<std::shared_mutex> guard;
  const T& value;
};

class Registry
{
  using Circles = std::unordered_map<std::string, Circle>;
  using Sets    = std::unordered_map<std::string, FigureSet>;
  using Calcs   = std::unordered_map<std::string, std::optional<CalcResult>>;

  public:
  ReadLock<Circles> readCircles()
  {
    return ReadLock(circles_lock, circles);
  }
  WriteLock<Circles> writeCircles()
  {
    return WriteLock(circles_lock, circles);
  }

  private:
  std::shared_mutex circles_lock;
  Circles circles;
  std::shared_mutex sets_lock;
  Sets sets;
  std::shared_mutex calcs_lock;
  Calcs calcs;
};