// Terms of use and privacy policy: region page (11) -> this page -> printer pages (21 or 22)
var m_RegionRaw = '';

function OnInit()
{
	TranslatePage();

	let strRegion = GetQueryString('region');
	if (strRegion != null)
		m_RegionRaw = strRegion;
}

function IsChinaRegion()
{
	return m_RegionRaw.toLowerCase() === 'china';
}

function SendOpenUrl( strUrl )
{
	var tSend = {};
	tSend['sequence_id'] = Math.round(new Date() / 1000);
	tSend['command'] = "common_openurl";
	tSend['url'] = strUrl;

	SendWXMessage( JSON.stringify(tSend) );
}

function OpenTermsOfUse()
{
	if (IsChinaRegion())
		SendOpenUrl("https://bambulab.cn/zh-cn/policies/terms");
	else
		SendOpenUrl("https://bambulab.com/en/policies/terms");
	return false;
}

function OpenPrivacyPolicy()
{
	if (IsChinaRegion())
		SendOpenUrl("https://bambulab.cn/zh-cn/policies/privacy");
	else
		SendOpenUrl("https://bambulab.com/en/policies/privacy");
	return false;
}

function SendClauseChoice( strAction )
{
	var tSend = {};
	tSend['sequence_id'] = Math.round(new Date() / 1000);
	tSend['command'] = "user_clause";
	tSend['data'] = {};
	tSend['data']['action'] = strAction;

	SendWXMessage( JSON.stringify(tSend) );
}

function GotoBack()
{
	window.location.href = "../12/index.html?dir=back&region=" + encodeURIComponent(m_RegionRaw);
}

function Decline()
{
	SendClauseChoice('refuse');
}

function Agree()
{
	SendClauseChoice('agree');

	RequestProfile();
}

// After the terms, go straight to choosing printers: one printer model goes to
// its own page (22), more go to the list (21).
function RequestProfile()
{
	var tSend = {};
	tSend['sequence_id'] = Math.round(new Date() / 1000);
	tSend['command'] = "request_userguide_profile";

	SendWXMessage( JSON.stringify(tSend) );
}

function HandleStudio( pVal )
{
	if (pVal['command'] == 'response_userguide_profile')
		HandleModelInfo(pVal['response']);
}

function HandleModelInfo( pVal )
{
	let Modellist = pVal["model"];
	if (Modellist != null && Modellist.length == 1)
		window.location.href = "../22/index.html";
	else
		window.location.href = "../21/index.html";
}
