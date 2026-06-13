$input v_color0, v_texcoord0

#include <bgfx_shader.sh>


SAMPLER2D(u_Sampler,0);


void main()
{
	vec4 col = texture2D(u_Sampler,v_texcoord0);
	gl_FragColor = v_color0 + (col * 0.00001);
}