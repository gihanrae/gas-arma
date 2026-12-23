modded class SCR_ArsenalComponent
{
	[Attribute("0", desc: "If true, pulls arsenal items from ALL playable factions' catalogs instead of just the assigned faction.", category: "Overwrite")]
	protected bool m_bShowAllFactionItems;

	override bool GetFilteredArsenalItems(out notnull array<SCR_ArsenalItem> filteredArsenalItems, EArsenalItemDisplayType requiresDisplayType = -1)
	{
		// Respect overwrite config path (and the checkbox above) untouched
		if (!m_bShowAllFactionItems || GetOverwriteArsenalConfig())
			return super.GetFilteredArsenalItems(filteredArsenalItems, requiresDisplayType);

		SCR_EntityCatalogManagerComponent catalogManager = SCR_EntityCatalogManagerComponent.GetInstance();
		if (!catalogManager)
			return false;

		array<Faction> allFactions = {};
		GetGame().GetFactionManager().GetFactionsList(allFactions);

		set<ResourceName> seen = new set<ResourceName>();

		foreach (Faction f : allFactions)
		{
			SCR_Faction scrFaction = SCR_Faction.Cast(f);
			if (!scrFaction)
				continue;

			array<SCR_ArsenalItem> factionItems = catalogManager.GetFilteredArsenalItems(
				GetSupportedArsenalItemTypes(), GetSupportedArsenalItemModes(),
				SCR_ArsenalManagerComponent.GetArsenalGameModeType_Static(), scrFaction, requiresDisplayType);

			foreach (SCR_ArsenalItem item : factionItems)
			{
				if (!item)
					continue;

				ResourceName res = item.GetItemResourceName();
				if (seen.Contains(res))
					continue;

				seen.Insert(res);
				filteredArsenalItems.Insert(item);
			}
		}

		// Include general/non-faction catalog items too
		array<SCR_ArsenalItem> generalItems = catalogManager.GetFilteredArsenalItems(
			GetSupportedArsenalItemTypes(), GetSupportedArsenalItemModes(),
			SCR_ArsenalManagerComponent.GetArsenalGameModeType_Static(), null, requiresDisplayType);

		foreach (SCR_ArsenalItem item : generalItems)
		{
			if (!item)
				continue;

			ResourceName res = item.GetItemResourceName();
			if (seen.Contains(res))
				continue;

			seen.Insert(res);
			filteredArsenalItems.Insert(item);
		}

		return !filteredArsenalItems.IsEmpty();
	}
}