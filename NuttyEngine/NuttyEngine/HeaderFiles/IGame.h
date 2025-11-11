

class IGame 
{
public:
	virtual void HandleInput(float dt) = 0;
	virtual void update(float dt) = 0;
	virtual void Render() = 0;
	virtual void init() = 0;
	virtual ~IGame() = default;
};