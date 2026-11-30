#include "PixelpartAccelerationField.h"
#include <godot_cpp/core/class_db.hpp>
#include <algorithm>

namespace godot {
PixelpartAccelerationField::PixelpartAccelerationField() : PixelpartForceField() {

}
PixelpartAccelerationField::~PixelpartAccelerationField() {

}

void PixelpartAccelerationField::init(pixelpart::Node* internalNode, pixelpart::EffectEngine* effectEnginePtr) {
	PixelpartForceField::init(internalNode, effectEnginePtr);

	accelerationField = dynamic_cast<pixelpart::AccelerationField*>(internalNode);
}

Ref<PixelpartAnimatedPropertyFloat3> PixelpartAccelerationField::get_acceleration_direction() const {
	if(!accelerationField) {
		return Ref<PixelpartAnimatedPropertyFloat3>();
	}

	Ref<PixelpartAnimatedPropertyFloat3> property;
	property.instantiate();
	property->init(&accelerationField->accelerationDirection());

	return property;
}
Ref<PixelpartAnimatedPropertyFloat> PixelpartAccelerationField::get_acceleration_direction_variance() const {
	if(!accelerationField) {
		return Ref<PixelpartAnimatedPropertyFloat>();
	}

	Ref<PixelpartAnimatedPropertyFloat> property;
	property.instantiate();
	property->init(&accelerationField->accelerationDirectionVariance());

	return property;
}
Ref<PixelpartAnimatedPropertyFloat> PixelpartAccelerationField::get_acceleration_strength_variance() const {
	if(!accelerationField) {
		return Ref<PixelpartAnimatedPropertyFloat>();
	}

	Ref<PixelpartAnimatedPropertyFloat> property;
	property.instantiate();
	property->init(&accelerationField->accelerationStrengthVariance());

	return property;
}

void PixelpartAccelerationField::set_acceleration_grid_size(Vector3i size) {
	if(!accelerationField) {
		return;
	}

	accelerationField->accelerationGrid(
		std::max(size.x, 1),
		std::max(size.y, 1),
		std::max(size.z, 1));
	accelerationField->randomizeAccelerationGrid(rng);
}
Vector3i PixelpartAccelerationField::get_acceleration_grid_size() const {
	if(!accelerationField) {
		return Vector3i(0, 0, 0);
	}

	return Vector3i(
		accelerationField->accelerationGridSizeX(),
		accelerationField->accelerationGridSizeY(),
		accelerationField->accelerationGridSizeZ());
}
int PixelpartAccelerationField::get_acceleration_grid_size_x() const {
	return accelerationField ? static_cast<int>(accelerationField->accelerationGridSizeX()) : 1;
}
int PixelpartAccelerationField::get_acceleration_grid_size_y() const {
	return accelerationField ? static_cast<int>(accelerationField->accelerationGridSizeY()) : 1;
}
int PixelpartAccelerationField::get_acceleration_grid_size_z() const {
	return accelerationField ? static_cast<int>(accelerationField->accelerationGridSizeZ()) : 1;
}

void PixelpartAccelerationField::_bind_methods() {
	ClassDB::bind_method(D_METHOD("get_acceleration_direction"), &PixelpartAccelerationField::get_acceleration_direction);
	ClassDB::bind_method(D_METHOD("get_acceleration_direction_variance"), &PixelpartAccelerationField::get_acceleration_direction_variance);
	ClassDB::bind_method(D_METHOD("get_acceleration_strength_variance"), &PixelpartAccelerationField::get_acceleration_strength_variance);
	ClassDB::bind_method(D_METHOD("set_acceleration_grid_size", "size"), &PixelpartAccelerationField::set_acceleration_grid_size);
	ClassDB::bind_method(D_METHOD("get_acceleration_grid_size"), &PixelpartAccelerationField::get_acceleration_grid_size);

	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "acceleration_direction", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_READ_ONLY), "", "get_acceleration_direction");
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "acceleration_direction_variance", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_READ_ONLY), "", "get_acceleration_direction_variance");
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "acceleration_strength_variance", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_READ_ONLY), "", "get_acceleration_strength_variance");
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR3I, "acceleration_grid_size"), "set_acceleration_grid_size", "get_acceleration_grid_size");

	// Deprecated
	ClassDB::bind_method(D_METHOD("get_acceleration_grid_size_x"), &PixelpartAccelerationField::get_acceleration_grid_size_x);
	ClassDB::bind_method(D_METHOD("get_acceleration_grid_size_y"), &PixelpartAccelerationField::get_acceleration_grid_size_y);
	ClassDB::bind_method(D_METHOD("get_acceleration_grid_size_z"), &PixelpartAccelerationField::get_acceleration_grid_size_z);
}
}
