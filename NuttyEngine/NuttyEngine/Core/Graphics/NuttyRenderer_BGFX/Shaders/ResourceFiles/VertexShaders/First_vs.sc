$input a_position ,a_colour0
$output v_colour0

void main()
{
    gl_position = mul(u_modelViewProjection, vec4(a_position, 1.0));
    v_colour0 = a_colour0;
    
}