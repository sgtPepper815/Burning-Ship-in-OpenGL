#version 400 core

out vec4 FragColor;

uniform float width;
uniform float height;

uniform float zoom;
uniform float centerX;
uniform float centerY;

void main() {
  double x = (gl_FragCoord.x - width * 0.4) / height;
  double y = -(gl_FragCoord.y - height * 0.3) / height;

  x = x * 2.0 / zoom + centerX;
  y = y * 2.0 / zoom + centerY;

  double zx = x;
  double zy = y;

  int iteration = 0;
  int MAX_ITERATION = int(100.0 + 50.0 * log2(max(zoom, 1.0)));

  while (zx * zx + zy * zy <= 4 && iteration < MAX_ITERATION) {
    double xtemp = zx * zx - zy * zy + x;
    zy = abs(2 * zx * zy) + y;
    zx = xtemp;
    iteration = iteration + 1;
  }

  if (iteration == MAX_ITERATION) {
    FragColor = vec4(0.0, 0.0, 0.0, 1.0);
  } else {
    float magnitude = length(vec2(zx, zy));

    float smoothIteration = float(iteration) + 1.0 - log2(log(magnitude));

    float t = clamp(smoothIteration / float(MAX_ITERATION), 0.0, 1.0);

    vec3 color = vec3(0.1, 0.4, 1.0);

    FragColor = vec4(pow(t, 0.3) * color, 1.0);
  }
}