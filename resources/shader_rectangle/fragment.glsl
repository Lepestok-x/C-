#version 330 core
uniform float u_time;
uniform vec2 u_resolution;
uniform vec2 u_mouse;
uniform vec3 currentColor;
uniform vec2 posSphere;
in vec2 fragTexCoord;
uniform sampler2D texture0;
out vec4 fragColor;
#define PI 3.14159265359
void main() {
    vec2 lihtPos = vec2(0.5);
    vec4 texColor = texture(texture0, fragTexCoord);
    vec2 uv = fragTexCoord * 2.0 - 1.0;
    vec2 mouse = (u_mouse / u_resolution) * 2.0 - 1.0;
    vec3 normal = normalize(vec3(uv.x, uv.y, 2.0));
    vec3 lightDir = normalize(vec3(lihtPos.x, lihtPos.y, 2.0));
    vec3 norMouse = normalize(vec3(mouse.x, mouse.y, 1.0));
    float light = max(dot(normal, lightDir), 0.0);
    vec2 sphere = vec2(0.0) + norMouse.xy;
    vec3  colorSphere = vec3(0.3);
    float radius = 0.3;
    float dist = distance(uv, sphere);
    float hardCicrle = 1.0 - step(radius, dist);
    float smooth_sphere = 1.0 - smoothstep(radius, radius, dist);
    vec3 red = vec3(1.0, 1.0, 1.0) * (light + 0.15);
    fragColor = vec4((texColor.rgb + (smooth_sphere * colorSphere)) * red, 1.0);
}
