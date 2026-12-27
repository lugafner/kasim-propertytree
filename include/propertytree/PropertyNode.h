/**	@file	PropertyNode.h
 *	@author	Lukas Gafner (lugafner)
 *	@bug	None
 */

#pragma once
#include "assert.h"
#include <shared_mutex>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

// Forward declarations of child classes
class IntPropertyNode;
class BoolPropertyNode;
class DoublePropertyNode;
class StringPropertyNode;
class EmptyPropertyNode;

// Forward declaration of exceptions;
class WrongTypeException;

/** @brief Parent Node class for property tree
 *  @warning
 *  - @b Circular References: Adding a node as its own ancestor (directly or
 * indirectly) will cause infinite recursion during destruction. Avoid cycles in
 * the tree structure.
 */
class PropertyNode {
public:
  PropertyNode(const std::string& key) : key_(key) {}
  virtual ~PropertyNode();

  /**
   * @brief String representation of the available node types
   */
  enum class NodeType { Int, Bool, Double, Empty, String };

  /**
   * @brief Get the node type for type checks
   * @return NodeType Type of the node
   * @note Must be overridden by all derived classes
   */
  virtual NodeType getType() const = 0;

  /**
   * @brief Returns the node type as string
   */
  static constexpr std::string_view typeAsString(NodeType type) {
    switch (type) {
    case NodeType::String:
      return std::string_view("String");
    case NodeType::Bool:
      return std::string_view("Bool");
    case NodeType::Double:
      return std::string_view("Double");
    case NodeType::Int:
      return std::string_view("Int");
    case NodeType::Empty:
      return std::string_view("Empty");
    }
    assert(false && "Unhandled NodeType");
    return std::string_view("Unknown");
  }

  /**
   * @brief Returns the child node with the specified key.
   * @param key The key of the child node to retrieve as string_view.
   * @return const PropertyNode* Pointer to the child node, or nullptr if not
   * found.
   */
  PropertyNode* getChild(std::string_view key) const;

  /**
   * @brief Returns all direct child nodes of this property node.
   * @return const std::vector<PropertyNode*> Vector containing pointers to
   * all direct children. Returns an empty vector if there are no children.
   */
  std::vector<PropertyNode*> getChildren() const;

  /**
   * @brief Returns the number of child nodes
   * @return size_t Number of children
   */
   size_t childCount() const;

  /**
   * @brief Returns the key of the node
   * @return std::string_view on the private member key
   */
  std::string_view getName() const { return std::string_view(key_); }

  /**
   * @brief Adds a new integer property node as a child.
   * @param key The key for the new property.
   * @param value The integer value to store.
   * @throws std::invalid_argument If the created node pointer is nullptr.
   */
  IntPropertyNode* addIntProperty(std::string_view key, const int value);

  /**
   * @brief Adds a new double property node as a child.
   * @param key The key for the new property.
   * @param value The double value to store.
   * @throws std::invalid_argument If the created node pointer is nullptr.
   */
  DoublePropertyNode* addDoubleProperty(std::string_view key,
                                        const double value);

  /**
   * @brief Adds a new boolean property node as a child.
   * @param key The key for the new property.
   * @param value The boolean value to store.
   * @throws std::invalid_argument If the created node pointer is nullptr.
   */
  BoolPropertyNode* addBoolProperty(std::string_view key, const bool value);

  /**
   * @brief Adds a new string property node as a child.
   * @param key The key for the new property.
   * @param value The string value to store.
   * @throws std::invalid_argument If the created node pointer is nullptr.
   */
  StringPropertyNode* addStringProperty(std::string_view key,
                                        const std::string& value);

  EmptyPropertyNode* addEmptyProperty(std::string_view key);

  /**
   * @brief Get the property value as integer
   * @return int The stored value as integer
   * @throws WrongTypeException If this node does not support integer
   * conversion
   * @note Must be overridden by derived classes that store integer values
   */
  virtual int getInt() const;

  /**
   * @brief Get the property value as double
   * @return double The stored value as double
   * @throws WrongTypeException If this node does not support double
   * conversion
   * @note Must be overridden by derived classes that store double values
   */
  virtual double getDouble() const;

  /**
   * @brief Get the property value as string
   * @return string& The stored value as const string reference
   * @throws WrongTypeException If this node does not support string
   * conversion
   * @note Must be overridden by derived classes that store string values
   */
  virtual const std::string& getString() const;

  /**
   * @brief Get the property value as boolean
   * @return bool The stored value as bool
   * @throws WrongTypeException If this node does not support bool conversion
   * @note Must be overridden by derived classes that store bool values
   */
  virtual bool getBool() const;

protected:
  const std::string key_; // The key used to get property by path
  std::unordered_map<std::string_view, PropertyNode*>
      children_; // Map holding the key and the pointer for each child
  mutable std::shared_mutex mutex_; // Mutex (must be mutable)

  /**
   * @brief Finds a child node by its key
   * @param key The key of the child node
   * @return PropertyNode* The pointer tho the child node or nullptr if the
   * child not exists
   * @warning The thread must be locked by the caller
   */
  PropertyNode* findChildImpl(std::string_view key) const;

  /**
   * @brief Validates that a pointer is no nullptr.
   * @tparam T The type of the pointer.
   * @param ptr The pointer to check.
   * @return T* The same pointer if valid.
   * @throws std::invalid_argument If the pointer is nullptr.
   */
  template <typename T> static T* checkPointer(T* ptr) {
    if (ptr == nullptr) {
      throw std::invalid_argument("Nullpointer for Property Node not allowed");
    } else {
      return ptr;
    }
  }
};
