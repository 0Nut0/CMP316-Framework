

//interface class to be used by dll file
class ID3D11Renderer 
{
public:
	virtual void beginScene() = 0;
	virtual void endScene() = 0;
	virtual void SetWindowDimensions(float x, float y) = 0;
	virtual void render() = 0;
	virtual ~ID3D11Renderer() = default;


};