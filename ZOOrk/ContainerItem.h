#pragma once

#include "Item.h"

class ContainerItem : public Item {
public:
    ContainerItem(const std::string& n, const std::string& d, bool t = false);

    void addItem(std::shared_ptr<Item> item);
    std::vector<std::shared_ptr<Item>> getContents();
    void clearContents();

protected:
    std::vector<std::shared_ptr<Item>> contents;
};