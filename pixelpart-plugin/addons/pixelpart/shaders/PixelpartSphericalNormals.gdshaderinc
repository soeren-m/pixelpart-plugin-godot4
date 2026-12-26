vec3 pixelpart_spherical_sprite_normal(vec3 normal, vec2 uv, float factor) {
	vec2 p = uv * 2.0 - 1.0;
	float r2 = min(dot(p, p), 1.0);
	float z = sqrt(1.0 - r2);

	vec3 bentNormal = normalize(vec3(p.x, p.y, z));

	return mix(normal, bentNormal, factor);
}

vec3 pixelpart_spherical_trail_normal(vec3 normal, vec3 sideDirection, float widthPosition, float factor) {
	float angle = widthPosition * factor * 1.5707963;

	return normalize(
		normalize(normal) * cos(angle) +
		normalize(sideDirection) * sin(angle));
}