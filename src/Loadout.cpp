#include "Loadout.h"
#include "Weapon.h"
#include "Globals.h"

void Loadout::_bind_methods() {
    // Binding the weight calculation and getter
    ClassDB::bind_method(D_METHOD("calculate_loadout_weight"), &Loadout::calculateLoadoutWeight);
    ClassDB::bind_method(D_METHOD("get_loadout_weight"), &Loadout::getLoadoutWeight);

    // Binding Weapon/Hardpoint interaction
    // NOTE: For these to work in GDScript, 'Weapon' and 'HardPoint' must also be GDCLASS-enabled
    ClassDB::bind_method(D_METHOD("get_weapon_at_index", "index"), &Loadout::getWeaponAtIndex);
    ClassDB::bind_method(D_METHOD("set_weapon_array_size", "size"), &Loadout::setWeaponArraySize);
    ClassDB::bind_method(D_METHOD("set_weapon_at_index", "index", "weapon"), &Loadout::setWeaponAtIndex);
    ClassDB::bind_method(D_METHOD("set_hardpoint_at_index", "index", "hardpoint"), &Loadout::setHardpointAtIndex);
    
    // Binding the logic method
    ClassDB::bind_method(D_METHOD("calculate_best_weapon_to_engage_with", "target"), &Loadout::calculateBestWeaponToEngageWith);
    ClassDB::add_property("Loadout", PropertyInfo(Variant::INT, "total_loadout_weight"), "set_weapon_array_size", "get_loadout_weight");

	ClassDB::bind_method(D_METHOD("manual_fire_called"), &Loadout::manualFirePressed);

}
godot::Loadout::Loadout() {
	this->hardPoints = Vector<HardPoint *>();
}


godot::Loadout::~Loadout() {
}


Loadout* Loadout::clone() {
    Loadout* newLoadout = memnew(Loadout);
    newLoadout->id = this->id;
    newLoadout->setWeaponArraySize(this->hardPoints.size());

    for (int i = 0; i < this->hardPoints.size(); i++) {
        if (this->hardPoints[i] != nullptr) {
            newLoadout->setHardpointAtIndex(i, this->hardPoints[i]->clone());
        }
    }

    newLoadout->calculateLoadoutWeight();
    return newLoadout;
}

void godot::Loadout::calculateLoadoutWeight() {
	int totalWeight = 0;
	for (size_t i = 0; i < this->hardPoints.size(); i++) {
		HardPoint *selectedHardpoint = this->hardPoints[i];
		if (selectedHardpoint && selectedHardpoint->getEquippedWeapon()) {
			totalWeight += selectedHardpoint->getEquippedWeapon()->getDropWeight();
		}
	}
	this->totalLoadoutWeight = totalWeight;
}

int16_t godot::Loadout::getLoadoutWeight() {
	return this->totalLoadoutWeight;
}

Weapon *godot::Loadout::getWeaponAtIndex(int index) {
	if (this->hardPoints.size() < index) {
		return nullptr;
	} else {
		return this->hardPoints[index]->getEquippedWeapon();
	}
}

HardPoint *godot::Loadout::getHardpointAtIndex(int index) {
	return this->hardPoints[index];
}

void godot::Loadout::setWeaponArraySize(int size) {
	this->hardPoints.resize(size);

	for (int i = 0; i < size; i++) {
		this->hardPoints.write[i] = nullptr;
	}
}

void godot::Loadout::setWeaponAtIndex(int index, Weapon *weapon) {
	this->hardPoints.get(index)->setEquippedWeapon(weapon);
}

void godot::Loadout::setHardpointAtIndex(int index, HardPoint *hardpoint) {
	if (index < 0 || index >= this->hardPoints.size()) {
		return;
	}

	HardPoint *old_hp = this->hardPoints.get(index);

	if (old_hp != nullptr) {
		if (old_hp != hardpoint) {
			memdelete(old_hp);
		}
	}

	this->hardPoints.set(index, hardpoint);
}

HardPoint *godot::Loadout::calculateBestWeaponToEngageWith(Vehicle *target) {
	return nullptr;
}

void godot::Loadout::manualFirePressed(int index) {
    // reduce the hardpoint, spawn the object 
    HardPoint* selectedHardpoint = this->hardPoints.get(index);
    Weapon* selectedWeapon = selectedHardpoint->getEquippedWeapon();

    if (selectedWeapon->getCapacity() <= 0) {
        // something has gone wrong, a previous check has failed
        // resulting in trying to drop a weapon
        // that no longer 'exists'
    }

    
    this->totalLoadoutWeight = this->totalLoadoutWeight - selectedWeapon->getDropWeight();
    selectedWeapon->setCapacity(selectedWeapon->getCapacity() - 1);
}

void godot::Loadout::setWeaponIcons() {
    GridContainer* pylonList = GlobalManager::get_pylon_list();
    
    if (!pylonList) {
        UtilityFunctions::printerr("GridContainer pylonList is null!");
        return;
    }

    if (pylonList->get_child_count() < this->hardPoints.size()){
        UtilityFunctions::printerr("Pylon count in UI is smaller than in logic");
        return;
    }
    
    for (int i = 0; i < this->hardPoints.size(); i++) {
        
        if (this->hardPoints[i] == nullptr) {
            Button* pylonButton = Object::cast_to<Button>(pylonList->get_child(i));
            if (pylonButton) {
                pylonButton->set_button_icon(Ref<Texture2D>());
                pylonButton->set_tooltip_text("Empty");
            }
            continue; 
        }

        Weapon* weapon = this->hardPoints[i]->getEquippedWeapon();
        
        if (weapon){
            UtilityFunctions::print("Weapon fetched");
            Button* pylonButton = Object::cast_to<Button>(pylonList->get_child(i));
            
            if (pylonButton) {
                pylonButton->set_button_icon(weapon->getWeaponMenuIcon());
                    pylonButton->set_tooltip_text(String::num(weapon->getCapacity(), 0) + "x " + weapon->getName());
            }
        } else {
            Button* pylonButton = Object::cast_to<Button>(pylonList->get_child(i));
            if (pylonButton) {
                pylonButton->set_button_icon(Ref<Texture2D>());
                pylonButton->set_tooltip_text("Empty");
            }
        }
    }
}

void godot::Loadout::clearWeaponIcons() {
	GridContainer* pylonList = GlobalManager::get_pylon_list();
	for (int i = 0; i < pylonList->get_child_count(); i++) {
		Button* pylonButton = Object::cast_to<Button>(pylonList->get_child(i));
		pylonButton->set_tooltip_text("");
		pylonButton->set_button_icon(Ref<Texture2D>());
	}
}
