#include "PixelpartEffect.h"
#include "PixelpartSystem.h"
#include "util/PixelpartUtil.h"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/rendering_server.hpp>
#include <godot_cpp/classes/viewport.hpp>
#include <godot_cpp/classes/camera3d.hpp>
#include <godot_cpp/classes/project_settings.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <pixelpart-runtime/types/Types.h>
#include <pixelpart-runtime/types/Id.h>
#include <pixelpart-runtime/types/VariantValue.h>
#include <pixelpart-runtime/effect/Transform.h>
#include <pixelpart-runtime/effect/Curve.h>
#include <pixelpart-runtime/effect/Effect.h>
#include <pixelpart-runtime/effect/ParticleType.h>
#include <pixelpart-runtime/engine/EffectEngine.h>
#include <pixelpart-runtime/engine/ParticleCollection.h>
#include <vector>
#include <algorithm>

namespace godot {
PixelpartEffect::PixelpartEffect() : VisualInstance3D() {
	ProjectSettings* settings = ProjectSettings::get_singleton();
	editorPreviewEnabled = static_cast<bool>(settings->get_setting("pixelpart/editor_preview", Variant(true)));

	set_notify_transform(true);
}
PixelpartEffect::~PixelpartEffect() {

}

void PixelpartEffect::_enter_tree() {
	if(Engine::get_singleton()->is_editor_hint() && !editorPreviewEnabled) {
		return;
	}

	apply_transform();
	apply_lod();
	effectRuntime.start();

	RenderingServer::get_singleton()->connect("frame_pre_draw", Callable(this, "draw"));
}
void PixelpartEffect::_exit_tree() {
	if(RenderingServer::get_singleton()->is_connected("frame_pre_draw", Callable(this, "draw"))) {
		RenderingServer::get_singleton()->disconnect("frame_pre_draw", Callable(this, "draw"));
	}
}

void PixelpartEffect::_process(double dt) {
	if(Engine::get_singleton()->is_editor_hint() && !editorPreviewEnabled) {
		return;
	}

	apply_lod();

	effectRuntime.advance(dt);

	for(pixelpart::Id eventId : effectRuntime.get_invoked_events()) {
		emit_signal("effect_event",
			static_cast<int>(eventId.value()), effectRuntime.get_event_name(eventId.value()));
	}

	if(!finishedSignalEmitted && effectRuntime.is_finished()) {
		finishedSignalEmitted = true;
		emit_signal("finished");
	}
}

void PixelpartEffect::_notification(int p_what) {
	switch(p_what) {
		case NOTIFICATION_TRANSFORM_CHANGED:
			apply_transform();
			break;
		default:
			break;
	}
}

void PixelpartEffect::draw() {
	if(Engine::get_singleton()->is_editor_hint() && !editorPreviewEnabled) {
		return;
	}
	if(!effectRuntime.get_effect_engine()) {
		return;
	}
	if(!get_viewport()) {
		return;
	}

	const pixelpart::Effect& effect = effectRuntime.get_effect();
	const pixelpart::EffectEngine* effectEngine = effectRuntime.get_effect_engine();

	for(const pixelpart::ParticleEmissionPair& emissionPair : effect.particleEmissionPairs()) {
		const pixelpart::ParticleCollection* particleCollection = effectEngine->state().particleCollection(
			emissionPair.emitterId, emissionPair.typeId);
		auto particleInstanceIt = particleInstances.find(emissionPair);
		if(!particleCollection || particleInstanceIt == particleInstances.end()) {
			continue;
		}

		particleInstanceIt->second->draw(*particleCollection,
			effectEngine->context(),
			static_cast<pixelpart::float_t>(effectScale));
	}
}

void PixelpartEffect::set_effect(Ref<PixelpartEffectResource> resource) {
	effectRuntime.reset_effect();

	finishedSignalEmitted = false;

	graphicsResourceProvider.clear();
	particleInstances.clear();

	effectResource = resource;
	if(effectResource.is_null()) {
		notify_property_list_changed();
		return;
	}

	effectResource->load();
	effectRuntime.set_effect(effectResource->get_asset().effect());

	if(!Engine::get_singleton()->is_editor_hint() || editorPreviewEnabled) {
		try {
			graphicsResourceProvider.load(effectRuntime.get_effect());

			for(const pixelpart::ParticleEmissionPair& emissionPair : effectRuntime.get_effect().particleEmissionPairs()) {
				particleInstances[emissionPair] = std::make_unique<PixelpartParticleInstance3D>(this,
					effectRuntime.get_effect(),
					emissionPair.emitterId,
					emissionPair.typeId,
					graphicsResourceProvider,
					PixelpartSystem::get_instance()->get_shader_provider(),
					PixelpartSystem::get_instance()->get_thread_pool());
			}
		}
		catch(const std::exception& e) {
			effectRuntime.reset_effect();
			UtilityFunctions::push_error(String("Failed to prepare resources for rendering: ") + String(e.what()));
		}
	}

	if(is_inside_tree()) {
		apply_transform();
		apply_lod();
		effectRuntime.start();
	}

	notify_property_list_changed();
}
Ref<PixelpartEffectResource> PixelpartEffect::get_effect() const {
	return effectResource;
}

void PixelpartEffect::play(bool state) {
	effectRuntime.play(state);
}
void PixelpartEffect::pause() {
	effectRuntime.play(false);
}
void PixelpartEffect::restart(bool clear) {
	effectRuntime.restart(clear);
}
void PixelpartEffect::reset() {
	effectRuntime.restart(false);
}
bool PixelpartEffect::is_playing() const {
	return effectRuntime.is_playing();
}
float PixelpartEffect::get_time() const {
	return effectRuntime.get_time();
}

void PixelpartEffect::set_loop(bool mode) {
	effectRuntime.set_loop(mode);
}
bool PixelpartEffect::get_loop() const {
	return effectRuntime.get_loop();
}

void PixelpartEffect::set_loop_time(float time) {
	effectRuntime.set_loop_time(time);
}
float PixelpartEffect::get_loop_time() const {
	return effectRuntime.get_loop_time();
}

void PixelpartEffect::set_warmup_time(float time) {
	effectRuntime.set_warmup_time(time);
}
float PixelpartEffect::get_warmup_time() const {
	return effectRuntime.get_warmup_time();
}

void PixelpartEffect::set_speed(float sp) {
	effectRuntime.set_speed(sp);
}
float PixelpartEffect::get_speed() const {
	return effectRuntime.get_speed();
}

void PixelpartEffect::set_frame_rate(float rate) {
	effectRuntime.set_frame_rate(rate);
}
float PixelpartEffect::get_frame_rate() const {
	return effectRuntime.get_frame_rate();
}

void PixelpartEffect::set_seed(int sd) {
	effectRuntime.set_seed(sd);
}
int PixelpartEffect::get_seed() const {
	return effectRuntime.get_seed();
}

void PixelpartEffect::enable_random_seed(bool mode) {
	effectRuntime.enable_random_seed(mode);
}
bool PixelpartEffect::is_random_seed_enabled() const {
	return effectRuntime.is_random_seed_enabled();
}

void PixelpartEffect::set_effect_scale(float scale) {
	effectScale = std::max(scale, 0.01f);
	apply_transform();
}
float PixelpartEffect::get_effect_scale() const {
	return effectScale;
}

void PixelpartEffect::set_inputs(Dictionary inputs) {
	effectRuntime.set_inputs(inputs);
}
Dictionary PixelpartEffect::get_inputs() const {
	return effectRuntime.get_inputs();
}

void PixelpartEffect::set_input_bool(String name, bool value) {
	effectRuntime.set_input(name, pixelpart::VariantValue::boolValue(value));
}
void PixelpartEffect::set_input_int(String name, int value) {
	effectRuntime.set_input(name, pixelpart::VariantValue::intValue(gd_to_pxpt(value)));
}
void PixelpartEffect::set_input_float(String name, float value) {
	effectRuntime.set_input(name, pixelpart::VariantValue::floatValue(gd_to_pxpt(value)));
}
void PixelpartEffect::set_input_float2(String name, Vector2 value) {
	effectRuntime.set_input(name, pixelpart::VariantValue::float2Value(gd_to_pxpt(value)));
}
void PixelpartEffect::set_input_float3(String name, Vector3 value) {
	effectRuntime.set_input(name, pixelpart::VariantValue::float3Value(gd_to_pxpt(value)));
}
void PixelpartEffect::set_input_float4(String name, Vector4 value) {
	effectRuntime.set_input(name, pixelpart::VariantValue::float4Value(gd_to_pxpt(value)));
}
bool PixelpartEffect::get_input_bool(String name) const {
	return effectRuntime.get_input(name).cast<bool>();
}
int PixelpartEffect::get_input_int(String name) const {
	return pxpt_to_gd(effectRuntime.get_input(name).cast<pixelpart::int_t>());
}
float PixelpartEffect::get_input_float(String name) const {
	return pxpt_to_gd(effectRuntime.get_input(name).cast<pixelpart::float_t>());
}
Vector2 PixelpartEffect::get_input_float2(String name) const {
	return pxpt_to_gd(effectRuntime.get_input(name).cast<pixelpart::float2_t>());
}
Vector3 PixelpartEffect::get_input_float3(String name) const {
	return pxpt_to_gd(effectRuntime.get_input(name).cast<pixelpart::float3_t>());
}
Vector4 PixelpartEffect::get_input_float4(String name) const {
	return pxpt_to_gd(effectRuntime.get_input(name).cast<pixelpart::float4_t>());
}
int PixelpartEffect::get_input_type(String name) const {
	return static_cast<int>(effectRuntime.get_input(name).type());
}
TypedArray<String> PixelpartEffect::get_input_names() const {
	return effectRuntime.get_input_names();
}

void PixelpartEffect::activate_trigger(String name) {
	effectRuntime.activate_trigger(name);
}
bool PixelpartEffect::is_trigger_activated(String name) const {
	return effectRuntime.is_trigger_activated(name);
}

void PixelpartEffect::spawn_particles(String particleEmitterName, String particleTypeName, int count) {
	effectRuntime.spawn_particles(particleEmitterName, particleTypeName, count);
}

Ref<PixelpartNode> PixelpartEffect::find_effect_node(String name) const {
	return effectRuntime.find_effect_node(name);
}
Ref<PixelpartNode> PixelpartEffect::get_effect_node(int id) const {
	return effectRuntime.get_effect_node(id);
}
Ref<PixelpartNode> PixelpartEffect::get_effect_node_at_index(int index) const {
	return effectRuntime.get_effect_node_at_index(index);
}

Ref<PixelpartParticleType> PixelpartEffect::find_particle_type(String name) const {
	return effectRuntime.find_particle_type(name);
}
Ref<PixelpartParticleType> PixelpartEffect::get_particle_type(int id) const {
	return effectRuntime.get_particle_type(id);
}
Ref<PixelpartParticleType> PixelpartEffect::get_particle_type_at_index(int index) const {
	return effectRuntime.get_particle_type_at_index(index);
}

Vector3 PixelpartEffect::to_effect_coordinates(Vector3 point) const {
	return point / effectScale;
}
Vector3 PixelpartEffect::from_effect_coordinates(Vector3 point) const {
	return point * effectScale;
}

void PixelpartEffect::apply_transform() {
	Basis basis = get_global_transform().get_basis().transposed();
	Vector3 origin = get_global_transform().get_origin();
	pixelpart::Transform transform = pixelpart::Transform(pixelpart::matrix4_t(
		pixelpart::float4_t(gd_to_pxpt(basis[0]), 0.0),
		pixelpart::float4_t(gd_to_pxpt(basis[1]), 0.0),
		pixelpart::float4_t(gd_to_pxpt(basis[2]), 0.0),
		pixelpart::float4_t(gd_to_pxpt(origin), 1.0)));

	for(pixelpart::Node& node : effectRuntime.get_effect().sceneGraph()) {
		if(node.parentId()) {
			continue;
		}

		node.position().keyframes({ pixelpart::Curve<pixelpart::float3_t>::Point{ 0.0,
			transform.position() / static_cast<pixelpart::float_t>(effectScale)
		} });
		node.rotation().keyframes({ pixelpart::Curve<pixelpart::float3_t>::Point{ 0.0,
			transform.rotation()
		} });
		node.scale().keyframes({ pixelpart::Curve<pixelpart::float3_t>::Point{ 0.0,
			transform.scale()
		} });
	}
}
void PixelpartEffect::apply_lod() {
	if(Engine::get_singleton()->is_editor_hint()) {
		effectRuntime.select_lod(0);
		return;
	}

	if(!get_viewport()) {
		return;
	}

	Camera3D* camera = get_viewport()->get_camera_3d();
	if(!camera) {
		return;
	}

	effectRuntime.select_lod(gd_to_pxpt(camera->get_global_position()) / static_cast<pixelpart::float_t>(effectScale));
}

void PixelpartEffect::_bind_methods() {
	ClassDB::bind_method(D_METHOD("draw"), &PixelpartEffect::draw);
	ClassDB::bind_method(D_METHOD("set_effect", "resource"), &PixelpartEffect::set_effect);
	ClassDB::bind_method(D_METHOD("get_effect"), &PixelpartEffect::get_effect);
	ClassDB::bind_method(D_METHOD("play", "state"), &PixelpartEffect::play, DEFVAL(true));
	ClassDB::bind_method(D_METHOD("pause"), &PixelpartEffect::pause);
	ClassDB::bind_method(D_METHOD("restart", "clear"), &PixelpartEffect::restart, DEFVAL(true));
	ClassDB::bind_method(D_METHOD("is_playing"), &PixelpartEffect::is_playing);
	ClassDB::bind_method(D_METHOD("get_time"), &PixelpartEffect::get_time);
	ClassDB::bind_method(D_METHOD("set_loop", "mode"), &PixelpartEffect::set_loop);
	ClassDB::bind_method(D_METHOD("get_loop"), &PixelpartEffect::get_loop);
	ClassDB::bind_method(D_METHOD("set_loop_time", "time"), &PixelpartEffect::set_loop_time);
	ClassDB::bind_method(D_METHOD("get_loop_time"), &PixelpartEffect::get_loop_time);
	ClassDB::bind_method(D_METHOD("set_warmup_time", "time"), &PixelpartEffect::set_warmup_time);
	ClassDB::bind_method(D_METHOD("get_warmup_time"), &PixelpartEffect::get_warmup_time);
	ClassDB::bind_method(D_METHOD("set_speed", "sp"), &PixelpartEffect::set_speed);
	ClassDB::bind_method(D_METHOD("get_speed"), &PixelpartEffect::get_speed);
	ClassDB::bind_method(D_METHOD("set_frame_rate", "rate"), &PixelpartEffect::set_frame_rate);
	ClassDB::bind_method(D_METHOD("get_frame_rate"), &PixelpartEffect::get_frame_rate);
	ClassDB::bind_method(D_METHOD("set_seed", "sd"), &PixelpartEffect::set_seed);
	ClassDB::bind_method(D_METHOD("get_seed"), &PixelpartEffect::get_seed);
	ClassDB::bind_method(D_METHOD("enable_random_seed", "mode"), &PixelpartEffect::enable_random_seed);
	ClassDB::bind_method(D_METHOD("is_random_seed_enabled"), &PixelpartEffect::is_random_seed_enabled);
	ClassDB::bind_method(D_METHOD("set_effect_scale", "scale"), &PixelpartEffect::set_effect_scale);
	ClassDB::bind_method(D_METHOD("get_effect_scale"), &PixelpartEffect::get_effect_scale);
	ClassDB::bind_method(D_METHOD("set_inputs", "inputs"), &PixelpartEffect::set_inputs);
	ClassDB::bind_method(D_METHOD("get_inputs"), &PixelpartEffect::get_inputs);
	ClassDB::bind_method(D_METHOD("set_input_bool", "name", "value"), &PixelpartEffect::set_input_bool);
	ClassDB::bind_method(D_METHOD("set_input_int", "name", "value"), &PixelpartEffect::set_input_int);
	ClassDB::bind_method(D_METHOD("set_input_float", "name", "value"), &PixelpartEffect::set_input_float);
	ClassDB::bind_method(D_METHOD("set_input_float2", "name", "value"), &PixelpartEffect::set_input_float2);
	ClassDB::bind_method(D_METHOD("set_input_float3", "name", "value"), &PixelpartEffect::set_input_float3);
	ClassDB::bind_method(D_METHOD("set_input_float4", "name", "value"), &PixelpartEffect::set_input_float4);
	ClassDB::bind_method(D_METHOD("get_input_bool", "name"), &PixelpartEffect::get_input_bool);
	ClassDB::bind_method(D_METHOD("get_input_int", "name"), &PixelpartEffect::get_input_int);
	ClassDB::bind_method(D_METHOD("get_input_float", "name"), &PixelpartEffect::get_input_float);
	ClassDB::bind_method(D_METHOD("get_input_float2", "name"), &PixelpartEffect::get_input_float2);
	ClassDB::bind_method(D_METHOD("get_input_float3", "name"), &PixelpartEffect::get_input_float3);
	ClassDB::bind_method(D_METHOD("get_input_float4", "name"), &PixelpartEffect::get_input_float4);
	ClassDB::bind_method(D_METHOD("get_input_type", "name"), &PixelpartEffect::get_input_type);
	ClassDB::bind_method(D_METHOD("get_input_names"), &PixelpartEffect::get_input_names);
	ClassDB::bind_method(D_METHOD("activate_trigger", "name"), &PixelpartEffect::activate_trigger);
	ClassDB::bind_method(D_METHOD("is_trigger_activated", "name"), &PixelpartEffect::is_trigger_activated);
	ClassDB::bind_method(D_METHOD("spawn_particles", "particleEmitterName", "particleTypeName", "count"), &PixelpartEffect::spawn_particles);
	ClassDB::bind_method(D_METHOD("find_effect_node", "name"), &PixelpartEffect::find_effect_node);
	ClassDB::bind_method(D_METHOD("get_effect_node", "id"), &PixelpartEffect::get_effect_node);
	ClassDB::bind_method(D_METHOD("get_effect_node_at_index", "index"), &PixelpartEffect::get_effect_node_at_index);
	ClassDB::bind_method(D_METHOD("find_particle_type", "name"), &PixelpartEffect::find_particle_type);
	ClassDB::bind_method(D_METHOD("get_particle_type", "id"), &PixelpartEffect::get_particle_type);
	ClassDB::bind_method(D_METHOD("get_particle_type_at_index", "index"), &PixelpartEffect::get_particle_type_at_index);
	ClassDB::bind_method(D_METHOD("to_effect_coordinates", "point"), &PixelpartEffect::to_effect_coordinates);
	ClassDB::bind_method(D_METHOD("from_effect_coordinates", "point"), &PixelpartEffect::from_effect_coordinates);

	ADD_SIGNAL(MethodInfo("finished"));
	ADD_SIGNAL(MethodInfo("effect_event",
		PropertyInfo(Variant::INT, "event_id"),
		PropertyInfo(Variant::STRING, "event_name")));

	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "effect", PROPERTY_HINT_RESOURCE_TYPE, "PixelpartEffectResource"), "set_effect", "get_effect");

	ADD_GROUP("Playback", "");
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "playing"), "play", "is_playing");
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "loop"), "set_loop", "get_loop");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "loop_time", PROPERTY_HINT_RANGE, "0.0,100.0,0.01,or_greater"), "set_loop_time", "get_loop_time");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "warmup_time", PROPERTY_HINT_RANGE, "0.0,10.0,0.01,or_greater"), "set_warmup_time", "get_warmup_time");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "speed", PROPERTY_HINT_RANGE, "0.01,10.0,0.01,or_greater,exp"), "set_speed", "get_speed");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "frame_rate", PROPERTY_HINT_RANGE, "1.0,100.0,1.0"), "set_frame_rate", "get_frame_rate");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "seed"), "set_seed", "get_seed");
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "random_seed"), "enable_random_seed", "is_random_seed_enabled");

	ADD_GROUP("Inputs", "");
	ADD_PROPERTY(PropertyInfo(Variant::DICTIONARY, "inputs"), "set_inputs", "get_inputs");

	ADD_GROUP("Rendering", "");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "effect_scale", PROPERTY_HINT_RANGE, "0.01,1000.0,0.01,or_greater,exp"), "set_effect_scale", "get_effect_scale");

	// Deprecated
	ClassDB::bind_method(D_METHOD("reset"), &PixelpartEffect::reset);
	ClassDB::bind_method(D_METHOD("find_node", "name"), &PixelpartEffect::find_effect_node);
	ClassDB::bind_method(D_METHOD("get_node_at_index", "index"), &PixelpartEffect::get_effect_node_at_index);
}
}
