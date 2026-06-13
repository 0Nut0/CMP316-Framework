$input v_color0

#include <bgfx_shader.sh>


SAMPLER2D(u_Sampler,0);


void main()
{
	vec4 col = texture2D(u_Sampler,vec2(0.0,0.0));
	gl_FragColor = v_color0 + (col * 0.00001);
}