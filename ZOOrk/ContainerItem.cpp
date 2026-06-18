#include "ContainerItem.h"

ContainerItem::ContainerItem(const std::string& n, const std::string& d, bool t): Item(n, d, t) {}

void ContainerItem::addItem(std::shared_ptr<Item> item) { 
    contents.push_back(std::move(item)); 
}

std::vector<std::shared_ptr<Item>> ContainerItem::getContents() { 
    return contents; 
}

void ContainerItem::clearContents() { 
    contents.clear(); 
}