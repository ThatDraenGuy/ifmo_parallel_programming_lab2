#include "Command.h"

#include "Registry.h"
#include <format>
#include <istream>
#include <memory>
#include <string>

std::unique_ptr<ICommand> CircleCommandDef::resolve(std::istream input)
{
  std::string name;
  int r, x, y;
  input >> name >> r >> x >> y;
  // TODO validation
  return std::make_unique<CircleCommand>(std::move(name), r, x, y);
}

std::string CircleCommand::execute(Registry& registry)
{
  auto circles       = registry.writeCircles();
  auto [it, success] = circles->try_emplace(name, r, x, y);
  if (success) {
    return "Successfully inserted a new circle";
  } else {
    return std::format("A cirlce with name '%s' already exists", name);
  }
}

std::string ShowCommand::execute(Registry& registry)
{
  auto circles = registry.readCircles();
  auto& circle = circles->at(name);
  return std::format("%d (%d, %d)", circle.r, circle.x, circle.y);
}
