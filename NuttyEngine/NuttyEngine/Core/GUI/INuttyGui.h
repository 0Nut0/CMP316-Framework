namespace Nutty
{
	struct INuttyGui
	{
		virtual void Init() = 0;
		virtual void Shutdown() = 0;
		virtual void Update(float _dt) = 0;
		virtual void HandleInput() = 0;
		virtual void RenderGUI() = 0;
	};
}