#pragma once

#include "Sprite.hpp"
#include "util/Cast.hpp"
#include "Variable.hpp"

const int LIST_ITEM_LIMIT = 200000;

namespace Data {
    inline std::any getVariable(RenderedTarget& target, const std::string& variableName) {
        const Variable* variable = target.lookupVariableByNameAndType(variableName, "", false);
        if (!variable) return 0.0;
        if (auto* scalar = std::get_if<std::any>(&variable->value)) {
            return *scalar;
        }
        return 0.0;
    }

    inline void setVariableTo(RenderedTarget& target, const std::string& variableName, const std::any& value) {
        Variable* variable = target.lookupVariableByNameAndType(variableName, "", false);
        if (variable) {
            variable->value = value;
            // TODO: if cloud variable, do cloud stuff
        }
    }

    inline void changeVariableBy(RenderedTarget& target, const std::string& variableName, const std::any& value) {
        Variable* variable = target.lookupVariableByNameAndType(variableName, "", false);
        if (variable) {
            const double castedValue = Cast::toNumber(variable->value);
            const double dValue = Cast::toNumber(value);
            const double newValue = castedValue + dValue;
            variable->value = newValue;
            // TODO: if cloud variable, do cloud stuff
        }
    }

    inline void changeMonitorVisibility(const std::string& variableId, const bool visible) {
        // Stub
    }

    inline void showVariable(const std::string& variableId) {
        changeMonitorVisibility(variableId, true);
    }

    inline void hideVariable(const std::string& variableId) {
        changeMonitorVisibility(variableId, false);
    }

    inline void showList(const std::string& listId) {
        changeMonitorVisibility(listId, true);
    }

    inline void hideList(const std::string& listId) {
        changeMonitorVisibility(listId, false);
    }

    // getListContents

    inline void addToList(RenderedTarget& target, const std::string& listName, const std::any& value) {
        Variable* variable = target.lookupVariableByNameAndType(listName, "list", true);
        if (variable) {
            if (auto* list = std::get_if<std::vector<std::any>>(&variable->value)) {
                if (list->size() < LIST_ITEM_LIMIT) {
                    list->push_back(value);
                }
            }
            // variable->_monitorUpToDate = false;
        }
    }

    inline void deleteOfList(RenderedTarget& target, const std::string& listName, const std::any& index) {
        Variable* variable = target.lookupVariableByNameAndType(listName, "list", true);
        if (!variable) return;

        auto* list = std::get_if<std::vector<std::any>>(&variable->value);
        if (!list) return;

        const Cast::ListIndex idx = Cast::toListIndex(index, list->size(), true);
        if (idx == Cast::LIST_INVALID()) {
            return;
        }
        if (idx == Cast::LIST_ALL()) {
            list->clear();
            return;
        }

        if (!std::holds_alternative<double>(idx)) {
            return;
        }

        const double numericIdx = std::get<double>(idx);
        if (numericIdx >= 1 && numericIdx <= static_cast<double>(list->size())) {
            list->erase(list->begin() + static_cast<size_t>(numericIdx - 1));
        }
        // variable->_monitorUpToDate = false;
    }

    inline void deleteAllOfList(RenderedTarget& target, const std::string& listName) {
        Variable* variable = target.lookupVariableByNameAndType(listName, "list", true);
        if (variable) {
            auto* list = std::get_if<std::vector<std::any>>(&variable->value);
            if (list) {
                list->clear();
            }
        }
    }

    inline void insertAtList(RenderedTarget& target, const std::string& listName, const std::any& item, const std::any& index) {
        // Stub
    }

    inline void replaceItemOfList(RenderedTarget& target, const std::string& listName, const std::any& index, const std::any& item) {
        // Stub
    }

    inline std::any getItemOfList(RenderedTarget& target, const std::string& listName, const std::any& index) {
        const Variable* variable = target.lookupVariableByNameAndType(listName, "list", true);
        if (!variable) {
            return "";
        }

        const auto* list = std::get_if<std::vector<std::any>>(&variable->value);
        if (!list) {
            return "";
        }

        const Cast::ListIndex idx = Cast::toListIndex(index, list->size(), true);

        if (idx == Cast::LIST_INVALID() || idx == Cast::LIST_ALL()) {
            return "";
        }

        if (!std::holds_alternative<double>(idx)) {
            return "";
        }

        const double numericIdx = std::get<double>(idx);
        if (numericIdx < 1.0 || numericIdx > static_cast<double>(list->size())) {
            return "";
        }

        return (*list)[static_cast<size_t>(numericIdx - 1.0)];
    }

    inline double getItemNumOfList(RenderedTarget& target, const std::string& listName, const std::any& item) {
        const Variable* variable = target.lookupVariableByNameAndType(listName, "list", true);
        if (!variable) {
            return 0.0;
        }
        const auto* list = std::get_if<std::vector<std::any>>(&variable->value);
        if (!list) {
            return 0.0;
        }
        for (size_t i = 0; i < list->size(); ++i) {
            if (Cast::compare((*list)[i], item) == 0.0) {
                return static_cast<double>(i + 1);
            }
        }
        return 0.0;
    }

    inline double lengthOfList(RenderedTarget& target, const std::string& listName) {
        const Variable* variable = target.lookupVariableByNameAndType(listName, "list", true);
        if (!variable) {
            return 0.0;
        }
        const auto* list = std::get_if<std::vector<std::any>>(&variable->value);
        if (!list) {
            return 0.0;
        }
        return static_cast<double>(list->size());
    }

    inline bool listContainsItem(RenderedTarget& target, const std::string& listName, const std::any& item) {
        const Variable* variable = target.lookupVariableByNameAndType(listName, "list", true);
        if (!variable) {
            return false;
        }
        const auto* list = std::get_if<std::vector<std::any>>(&variable->value);
        if (!list) {
            return false;
        }
        for (const auto& listItem : *list) {
            if (Cast::compare(listItem, item) == 0.0) {
                return true;
            }
        }
        return false;
    }
}