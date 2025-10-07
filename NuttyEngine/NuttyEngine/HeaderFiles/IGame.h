

class IGame 
{
public:
	virtual void update(float dt) = 0;
	virtual void init() = 0;
	virtual ~IGame() = default;
};