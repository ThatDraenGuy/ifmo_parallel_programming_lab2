#pragma once

#include "Registry.h"
#include <istream>
#include <memory>
#include <vector>

class ICommand
{
  public:
  virtual std::string execute(Registry& registry) = 0;
};

class CircleCommand : public ICommand
{
  public:
  CircleCommand(std::string&& name, int r, int x, int y)
      : name(name)
      , r(r)
      , x(x)
      , y(y)
  {
  }

  std::string execute(Registry& registry) override;

  private:
  std::string name;
  int r, x, y;
};

class SetCommand : public ICommand
{
  public:
  SetCommand(std::string&& name, std::vector<std::string>&& figures)
      : name(name)
      , figures(figures)
  {
  }

  std::string execute(Registry& registry) override;

  private:
  std::string name;
  std::vector<std::string> figures;
};

class ShowCommand : public ICommand
{
  public:
  ShowCommand(std::string&& name)
      : name(name)
  {
  }

  std::string execute(Registry& registry) override;

  private:
  std::string name;
};

class ShowSetCommand : public ICommand
{
  public:
  ShowSetCommand(std::string&& name)
      : name(name)
  {
  }

  std::string execute(Registry& registry) override;

  private:
  std::string name;
};


class FrameCommand : public ICommand
{
  public:
  FrameCommand(std::string&& name)
      : name(name)
  {
  }

  std::string execute(Registry& registry) override;

  private:
  std::string name;
};

class FrameSetCommand : public ICommand
{
  public:
  FrameSetCommand(std::string&& name)
      : name(name)
  {
  }

  std::string execute(Registry& registry) override;

  private:
  std::string name;
};

class AreaOnCommand : public ICommand
{
  public:
  AreaOnCommand(std::string&& calcName, std::string&& setName, int seed, int threads, int tries)
      : calcName(calcName)
      , setName(setName)
      , seed(seed)
      , threads(threads)
      , tries(tries)
  {
  }

  std::string execute(Registry& registry) override;

  private:
  std::string calcName;
  std::string setName;
  int seed, threads, tries;
};

class StatusCommand : public ICommand
{
  public:
  StatusCommand(std::string&& calcName)
      : calcName(calcName)
  {
  }

  std::string execute(Registry& registry) override;

  private:
  std::string calcName;
};

class WaitCommand : public ICommand
{
  public:
  WaitCommand(std::string&& calcName)
      : calcName(calcName)
  {
  }

  std::string execute(Registry& registry) override;

  private:
  std::string calcName;
};


class ICommandDef
{
  public:
  virtual std::string name() const                              = 0;
  virtual std::unique_ptr<ICommand> resolve(std::istream input) = 0;
};

class CircleCommandDef : public ICommandDef
{
  public:
  std::string name() const override
  {
    return "circle";
  }
  std::unique_ptr<ICommand> resolve(std::istream input) override;
};

class SetCommandDef : public ICommandDef
{
  public:
  std::string name() const override
  {
    return "set";
  }
  std::unique_ptr<ICommand> resolve(std::istream input) override;
};

class ShowCommandDef : public ICommandDef
{
  public:
  std::string name() const override
  {
    return "show";
  }
  std::unique_ptr<ICommand> resolve(std::istream input) override;
};

class ShowSetCommandDef : public ICommandDef
{
  public:
  std::string name() const override
  {
    return "showset";
  }
  std::unique_ptr<ICommand> resolve(std::istream input) override;
};

class FrameCommandDef : public ICommandDef
{
  public:
  std::string name() const override
  {
    return "frame";
  }
  std::unique_ptr<ICommand> resolve(std::istream input) override;
};

class FrameSetCommandDef : public ICommandDef
{
  public:
  std::string name() const override
  {
    return "frameset";
  }
  std::unique_ptr<ICommand> resolve(std::istream input) override;
};

class AreaOnCommandDef : public ICommandDef
{
  public:
  std::string name() const override
  {
    return "area-on";
  }
  std::unique_ptr<ICommand> resolve(std::istream input) override;
};

class StatusCommandDef : public ICommandDef
{
  public:
  std::string name() const override
  {
    return "status";
  }
  std::unique_ptr<ICommand> resolve(std::istream input) override;
};

class WaitCommandDef : public ICommandDef
{
  public:
  std::string name() const override
  {
    return "wait";
  }
  std::unique_ptr<ICommand> resolve(std::istream input) override;
};