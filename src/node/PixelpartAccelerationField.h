#ifndef PIXELPART_ACCELERATION_FIELD_H
#define PIXELPART_ACCELERATION_FIELD_H

#include "PixelpartForceField.h"
#include "../property/PixelpartAnimatedPropertyFloat.h"
#include "../property/PixelpartAnimatedPropertyFloat3.h"
#include <pixelpart-runtime/effect/AccelerationField.h>
#include <random>

namespace godot {
/**
 * @brief Force field that accelerates particles towards a given direction.
 *
 * Acceleration fields also allow you to subdivide the force area with a grid,
 * where each grid cell has a different force direction and strength.
 * This can be useful for organic looking particle motion.
 */
class PixelpartAccelerationField : public PixelpartForceField {
	GDCLASS(PixelpartAccelerationField, PixelpartForceField)

public:
	PixelpartAccelerationField();
	virtual ~PixelpartAccelerationField();

#ifdef DOXYGEN
	/**
	 * @brief Direction in which particles are accelerated, in degrees.
	 *
	 * For 3D effects, the direction is composed of roll, yaw and pitch.
	 */
	Ref<PixelpartAnimatedPropertyFloat3> acceleration_direction;

	/**
	 * @brief How much the force direction varies between cells of the grid.
	 */
	Ref<PixelpartAnimatedPropertyFloat> acceleration_direction_variance;

	/**
	 * @brief How much the force strength varies between cells of the grid.
	 */
	Ref<PixelpartAnimatedPropertyFloat> acceleration_strength_variance;

	/**
	 * @brief The number of grid cells of the force field grid.
	 */
	Vector3i acceleration_grid_size;
#endif

	virtual void init(pixelpart::Node* internalNode, pixelpart::EffectEngine* effectEnginePtr) override;

	/**
	 * @brief Direction in which particles are accelerated, in degrees.
	 * For 3D effects, the direction is composed of roll, yaw and pitch.
	 *
	 * @return Acceleration direction property
	 */
	Ref<PixelpartAnimatedPropertyFloat3> get_acceleration_direction() const;

	/**
	 * @brief How much the force direction varies between cells of the grid.
	 *
	 * @return Acceleration direction variance property
	 */
	Ref<PixelpartAnimatedPropertyFloat> get_acceleration_direction_variance() const;

	/**
	 * @brief How much the force strength varies between cells of the grid.
	 *
	 * @return Acceleration strength variance property
	 */
	Ref<PixelpartAnimatedPropertyFloat> get_acceleration_strength_variance() const;

	/**
	 * @brief Set the number of cells in each dimension of the force field grid.
	 *
	 * Each cell of the grid varies in direction and strength determined by the direction and strength variance values.
	 *
	 * @param size Number of cells in X, Y and Z direction
	 */
	void set_acceleration_grid_size(Vector3i size);

	/**
	 * @brief The number of grid cells of the force field grid.
	 *
	 * @return Number of cells in X, Y and Z direction
	 */
	Vector3i get_acceleration_grid_size() const;

	/**
	 * @brief The number of grid cells on the X axis of the force field grid.
	 *
	 * @deprecated Use `get_acceleration_grid_size` instead.
	 *
	 * @return Size on X axis
	 */
	int get_acceleration_grid_size_x() const;

	/**
	 * @brief The number of grid cells on the Y axis of the force field grid.
	 *
	 * @deprecated Use `get_acceleration_grid_size` instead.
	 *
	 * @return Size on Y axis
	 */
	int get_acceleration_grid_size_y() const;

	/**
	 * @brief The number of grid cells on the Z axis of the force field grid.
	 *
	 * @deprecated Use `get_acceleration_grid_size` instead.
	 *
	 * @return Size on Z axis
	 */
	int get_acceleration_grid_size_z() const;

protected:
	static void _bind_methods();

private:
	pixelpart::AccelerationField* accelerationField = nullptr;

	std::mt19937 rng;
};
}

#endif
