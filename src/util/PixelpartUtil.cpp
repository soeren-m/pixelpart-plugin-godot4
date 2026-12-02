#include "PixelpartUtil.h"
#include <cstdint>
#include <cmath>

namespace godot {
int pxpt_to_gd(pixelpart::int_t v) {
	return static_cast<int>(v);
}
float pxpt_to_gd(pixelpart::float_t v) {
	return static_cast<float>(v);
}
Vector2 pxpt_to_gd(const pixelpart::float2_t& v) {
	return Vector2(v.x, v.y);
}
Vector3 pxpt_to_gd(const pixelpart::float3_t& v) {
	return Vector3(v.x, v.y, v.z);
}
Vector4 pxpt_to_gd(const pixelpart::float4_t& v) {
	return Vector4(v.x, v.y, v.z, v.w);
}
Color pxpt_to_gd_color(const pixelpart::float4_t& v) {
	return Color(v.x, v.y, v.z, v.w);
}
Variant pxpt_to_gd(const pixelpart::VariantValue& v) {
	switch(v.type()) {
		case pixelpart::VariantValue::typeBool:
			return Variant(v.get<bool>());
		case pixelpart::VariantValue::typeInt:
			return Variant(v.get<pixelpart::int_t>());
		case pixelpart::VariantValue::typeFloat:
			return Variant(v.get<pixelpart::float_t>());
		case pixelpart::VariantValue::typeFloat2:
			return Variant(pxpt_to_gd(v.get<pixelpart::float2_t>()));
		case pixelpart::VariantValue::typeFloat3:
			return Variant(pxpt_to_gd(v.get<pixelpart::float3_t>()));
		case pixelpart::VariantValue::typeFloat4:
			return Variant(pxpt_to_gd(v.get<pixelpart::float4_t>()));
		default:
			return Variant();
	}
}
String pxpt_to_gd(const std::string& s) {
	return String::utf8(s.c_str(), static_cast<std::int64_t>(s.size()));
}

pixelpart::int_t gd_to_pxpt(int v) {
	return static_cast<pixelpart::int_t>(v);
}
pixelpart::float_t gd_to_pxpt(float v) {
	return static_cast<pixelpart::float_t>(v);
}
pixelpart::float2_t gd_to_pxpt(const Vector2& v) {
	return pixelpart::float2_t(v.x, v.y);
}
pixelpart::float3_t gd_to_pxpt(const Vector3& v) {
	return pixelpart::float3_t(v.x, v.y, v.z);
}
pixelpart::float4_t gd_to_pxpt(const Vector4& v) {
	return pixelpart::float4_t(v.x, v.y, v.z, v.w);
}
pixelpart::float4_t gd_to_pxpt(const Color& v) {
	return pixelpart::float4_t(v.r, v.g, v.b, v.a);
}
pixelpart::VariantValue gd_to_pxpt(const Variant& v) {
	switch(v.get_type()) {
		case Variant::BOOL:
			return pixelpart::VariantValue::boolValue(static_cast<bool>(v));
		case Variant::INT:
			return pixelpart::VariantValue::intValue(static_cast<std::int64_t>(v));
		case Variant::FLOAT:
			return pixelpart::VariantValue::floatValue(static_cast<double>(v));
		case Variant::VECTOR2:
			return pixelpart::VariantValue::float2Value(gd_to_pxpt(static_cast<Vector2>(v)));
		case Variant::VECTOR3:
			return pixelpart::VariantValue::float3Value(gd_to_pxpt(static_cast<Vector3>(v)));
		case Variant::VECTOR4:
			return pixelpart::VariantValue::float4Value(gd_to_pxpt(static_cast<Vector4>(v)));
		case Variant::COLOR:
			return pixelpart::VariantValue::float4Value(gd_to_pxpt(static_cast<Color>(v)));
		default:
			return pixelpart::VariantValue();
	}
}
std::string gd_to_pxpt(const String& s) {
	return std::string(s.utf8().get_data());
}
}
