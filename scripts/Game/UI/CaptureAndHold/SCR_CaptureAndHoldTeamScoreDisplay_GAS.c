modded class SCR_CaptureAndHoldTeamScoreDisplay
{
	[Attribute("{YOUR_GUID}UI/Layouts/HUD/CaptureAndHold/CaptureAndHoldScoreTeam.layout", params: "layout")]
	protected ResourceName m_rTeamScoreLayout;

	override void DisplayStartDraw(IEntity owner)
	{
		if (!m_wRoot)
		{
			Print("SCR_CaptureAndHoldDisplay could not create scoring layout!");
			return;
		}

		m_wScoringFrame = m_wRoot.FindAnyWidget("Score_Root");

		array<SCR_CaptureAndHoldArea> areas = {};
		m_pAreaManager.GetAreas(areas);
		CreateObjectiveDisplays(areas);

		array<Faction> factions = {};
		int count = GetGame().GetFactionManager().GetFactionsList(factions);

		SCR_Faction faction;
		for (int i = count - 1; i >= 0; i--)
		{
			faction = SCR_Faction.Cast(factions[i]);
			if (!faction || !faction.IsPlayable())
				factions.RemoveOrdered(i);
		}
		// Original "must be 2" check removed — any count works now

		Widget scoreContainer = m_wRoot.FindAnyWidget("Score_Container");
		if (!scoreContainer)
		{
			Print("SCR_CaptureAndHoldTeamScoreDisplay: Score_Container not found!", LogLevel.ERROR);
			return;
		}

		foreach (Faction f : factions)
		{
			Widget block = GetGame().GetWorkspace().CreateWidgets(m_rTeamScoreLayout, scoreContainer);
			if (!block)
				continue;

			ref SCR_CaptureAndHoldTeamScoreDisplayObject obj = new SCR_CaptureAndHoldTeamScoreDisplayObject(block, f);
			m_aScoringElements.Insert(obj);
		}

		m_wRemainingTimeWidget = TextWidget.Cast(m_wRoot.FindAnyWidget("RemainingTime"));
	}
}