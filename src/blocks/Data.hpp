#pragma once

#include "Sprite.hpp"
#include "util/Cast.hpp"
#include "Variable.hpp"

const int LIST_ITEM_LIMIT = 200000;

namespace Data {
    inline void setVariableTo(RenderedTarget& target, const std::string& variableName, const Value& value) {
        Variable* variable = target.lookupVariableByNameAndType(variableName, "", true);
        if (variable) {
            variable->value = value;
            // TODO: if cloud variable, do cloud stuff
        }
    }

    inline void changeVariableBy(RenderedTarget& target, const std::string& variableName, const Value& value) {
        Variable* variable = target.lookupVariableByNameAndType(variableName, "", true);
        if (variable) {
            const double castedValue = Cast::toNumber(variable->value);
            const double dValue = Cast::toNumber(value);
            const double newValue = castedValue + dValue;
            variable->value = newValue;
            // TODO: if cloud variable, do cloud stuff
        }
    }

    inline void changeMonitorVisibility(const double variableId, const bool visible) {
        // Stub
    }

    inline void showVariable(const double variableId) {
        changeMonitorVisibility(variableId, true);
    }

    inline void hideVariable(const double variableId) {
        changeMonitorVisibility(variableId, false);
    }

    inline void showList(const double listId) {
        changeMonitorVisibility(listId, true);
    }

    inline void hideList(const double listId) {
        changeMonitorVisibility(listId, false);
    }

    // getListContents

    inline void addToList(RenderedTarget& target, const std::string& listName, const Value& value) {
        Variable* variable = target.lookupVariableByNameAndType(listName, "list", true);
        if (variable && std::holds_alternative<std::vector<Value>>(variable->value)) {
            auto& list = std::get<std::vector<Value>>(variable->value);
            if (list.size() < LIST_ITEM_LIMIT) {
                list.push_back(value);
            }
            // variable->_monitorUpToDate = false;
        }
    }

    inline void deleteOfList(RenderedTarget& target, const std::string& listName, const Value& index) {
        Variable* variable = target.lookupVariableByNameAndType(listName, "list", true);
        if (!variable || !std::holds_alternative<std::vector<Value>>(variable->value)) {
            return;
        }

        auto& list = std::get<std::vector<Value>>(variable->value);
        const Cast::ListIndex idx = Cast::toListIndex(index, list.size(), true);
        if (idx == Cast::LIST_INVALID()) {
            return;
        }
        if (idx == Cast::LIST_ALL()) {
            list.clear();
            return;
        }

        if (!std::holds_alternative<double>(idx)) {
            return;
        }

        const double numericIdx = std::get<double>(idx);
        if (numericIdx >= 1 && numericIdx <= static_cast<double>(list.size())) {
            list.erase(list.begin() + static_cast<size_t>(numericIdx - 1));
        }
        // variable->_monitorUpToDate = false;
    }

    inline void deleteAllOfList(RenderedTarget& target, const std::string& listName) {
        Variable* variable = target.lookupVariableByNameAndType(listName, "list", true);
        if (variable && std::holds_alternative<std::vector<Value>>(variable->value)) {
            auto& list = std::get<std::vector<Value>>(variable->value);
            list.clear();
        }
    }

    inline void insertAtList(RenderedTarget& target, const std::string& listName, const Value& item, const Value& index) {
        // Stub
    }

    inline void replaceItemOfList(RenderedTarget& target, const std::string& listName, const Value& index, const Value& item) {
        // Stub
    }

    inline Value getItemOfList(RenderedTarget& target, const std::string& listName, const Value& index) {
        const Variable* variable = target.lookupVariableByNameAndType(listName, "list", true);
        if (!variable || !std::holds_alternative<std::vector<Value>>(variable->value)) {
            return "";  // Return empty string if list not found
        }

        const auto& list = std::get<std::vector<Value>>(variable->value);
        const Cast::ListIndex idx = Cast::toListIndex(index, list.size(), true);

        if (idx == Cast::LIST_INVALID() || idx == Cast::LIST_ALL()) {
            return "";  // Invalid/special index for single-item read
        }

        if (!std::holds_alternative<double>(idx)) {
            return "";
        }

        const double numericIdx = std::get<double>(idx);
        if (numericIdx < 1.0 || numericIdx > static_cast<double>(list.size())) {
            return "";
        }

        return list[static_cast<size_t>(numericIdx - 1.0)];
    }

    inline double getItemNumOfList(RenderedTarget& target, const std::string& listName, const Value& item) {
        const Variable* variable = target.lookupVariableByNameAndType(listName, "list", true);
        if (!variable || !std::holds_alternative<std::vector<Value>>(variable->value)) {
            return 0.0;  // Return 0 if list not found
        }
        const auto& list = std::get<std::vector<Value>>(variable->value);
        for (size_t i = 0; i < list.size(); ++i) {
            if (Cast::compare(list[i], item) == 0.0) {
                return static_cast<double>(i + 1);  // Return 1-based index
            }
        }
        return 0.0;  // Return 0 if item not found
    }

    inline double lengthOfList(RenderedTarget& target, const std::string& listName) {
        const Variable* variable = target.lookupVariableByNameAndType(listName, "list", true);
        if (!variable || !std::holds_alternative<std::vector<Value>>(variable->value)) {
            return 0.0;  // Return 0 if list not found
        }
        return static_cast<double>(std::get<std::vector<Value>>(variable->value).size());
    }

    inline bool listContainsItem(RenderedTarget& target, const std::string& listName, const Value& item) {
        const Variable* variable = target.lookupVariableByNameAndType(listName, "list", true);
        if (!variable || !std::holds_alternative<std::vector<Value>>(variable->value)) {
            return false;  // Return false if list not found
        }
        const auto& list = std::get<std::vector<Value>>(variable->value);
        for (const auto& listItem : list) {
            if (Cast::compare(listItem, item) == 0.0) {
                return true;
            }
        }
        return false;
    }
}